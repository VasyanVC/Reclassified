/* AMD FidelityFX FSR 2.3.4 on SDL_GPU. Included once from fsr.c.
 * The two algorithms share the device, projection, sampler and upload code.
 * The depth, lock and accumulation schedules are different. FSR 2 writes
 * dilated motion for the next depth clip and clears reconstructed depth in
 * ComputeLock, after the last read by the current frame. */
typedef struct {
    int32_t render[2], max_render[2], display[2], input[2];
    int32_t luma[2], mip, frame;
    float view[4], jitter[2], mv[2], scale[2], cancel[2];
    float exposure, previous_exposure, tan_half_fov, phases;
    float dt, dynamic_res_change, meters, pad;
} Fsr2Constants;
_Static_assert(sizeof(Fsr2Constants) == 128, "FSR 2 cbFSR2_t layout");

static int fsr2_dispatch(SDL_GPUDevice *dev, SDL_GPUCommandBuffer **cmdp, const FsrFrame *f) {
    SDL_GPUCommandBuffer *cmd = *cmdp;
    const int perm = (f->hdr ? 2 : 0) | (f->inverted ? 1 : 0);
    const int reset = F.first || f->reset || F.history_inverted != !!f->inverted;
    const int prev = F.frame_index & 1, next = !prev;
    const uint32_t gx = (f->rw+7)/8, gy = (f->rh+7)/8, dx = (f->dw+7)/8, dy = (f->dh+7)/8;
    const uint32_t sx = (f->rw+63)/64, sy = (f->rh+63)/64;
    const int sharpen = f->sharpness >= 0;
    SDL_GPUTexture *motion = prev ? F.prev_mv : F.dil_mv;
    SDL_GPUTexture *previous = prev ? F.dil_mv : F.prev_mv;
    SDL_GPUBuffer *depth[] = { F.rpnd };
    prof_half = 0;
    if (F.first) clear(cmd, F.zero8, 0, 0,0,0,0);
    if (reset) {
        clear(cmd, previous, 0, 0,0,0,0);
        clear(cmd, F.lock[prev], 0, 0,0,0,0);
        clear(cmd, F.upscaled[prev], 0, 0,0,0,0);
        clear(cmd, F.luma_hist[prev], 0, 0,0,0,0);
        clear(cmd, F.new_locks, 0, 0,0,0,0);
        clear(cmd, F.frame_info, 0, -1.0f,1.e8f,0,0);
        clear(cmd, F.spd, 0, 0,0,0,0);
        clear(cmd, F.spd, 1, 0,0,0,0);
        uint32_t init[4] = { f->rw*f->rh, f->inverted ? 0u : 0x3f800000u, 0u, 0u };
        const uint32_t count = (init[0]+63)/64, cols = count > 65535 ? 1024 : count;
        SDL_GPUBuffer *buffers[] = { F.rpnd, F.spd_counter };
        SDL_PushGPUComputeUniformData(cmd, 0, init, sizeof init);
        if (!run(dev,cmd,P2_CLEARS,0,NULL,NULL,NULL,NULL,buffers,cols,(count+cols-1)/cols)) goto failed;
    }
    if (F.keep) {
        if (!F.kept_in) F.kept_in = tex(dev,SDL_GPU_TEXTUREFORMAT_R16G16B16A16_FLOAT,f->rw,f->rh,1,
                                       SDL_GPU_TEXTUREUSAGE_SAMPLER | SDL_GPU_TEXTUREUSAGE_COLOR_TARGET);
        if (F.kept_in) {
            SDL_GPUBlitInfo copy = {
                .source={.texture=f->color,.w=f->rw,.h=f->rh}, .destination={.texture=F.kept_in,.w=f->rw,.h=f->rh},
                .load_op=SDL_GPU_LOADOP_DONT_CARE,.filter=SDL_GPU_FILTER_NEAREST };
            SDL_BlitGPUTexture(cmd,&copy);
        }
    }

    Constants *history = &F.c;
    depth_to_view(history,f);
    const float ratio = (float)f->dw / f->rw;
    history->frameIndex = reset ? 0.f : history->frameIndex+1.f;
    history->jitterPhaseCount = (float)(int)(8.f*ratio*ratio);
    history->motionVectorScale[0] = -1.f;
    history->motionVectorScale[1] = 1.f;
    memcpy(history->previousFrameJitterOffset,history->jitterOffset,sizeof history->jitterOffset);
    history->jitterOffset[0] = f->jitter_x;
    history->jitterOffset[1] = f->jitter_y;
    history->deltaTime = fminf(1.f, fmaxf(0.f,f->frame_ms/1000.f));
    /* SPD samples normalized coordinates over the full colour allocation.
     * Every other pass addresses the visible raster and its local history. */
    Fsr2Constants c = {
        .render={f->rw,f->rh}, .max_render={f->rw,f->rh}, .display={f->dw,f->dh},
        .input={f->input_width ? f->input_width : f->rw,f->rh},
        .luma={f->rw/32,f->rh/32}, .mip=4, .frame=(int32_t)history->frameIndex,
        .jitter={f->jitter_x,f->jitter_y}, .mv={-1.f,1.f}, .scale={(float)f->rw/f->dw,(float)f->rh/f->dh},
        .exposure=1.f, .previous_exposure=1.f, .tan_half_fov=history->tanHalfFOV,
        .phases=history->jitterPhaseCount, .dt=history->deltaTime, .meters=1.f };
    memcpy(c.view,history->deviceToViewDepth,sizeof c.view);
    SDL_PushGPUComputeUniformData(cmd,0,&c,sizeof c);
    /* Timing mode deliberately submits individual passes, so rebind cbFSR2. */
    #define PASS2(p,inputs,ro,outputs,levels,buf,x,y) do { \
        if (!run(dev,cmd,(p),perm,inputs,ro,outputs,levels,buf,x,y)) goto failed; \
        if (prof_on()) { \
            if (!step(dev,&cmd,(p))) { F.first=1; *cmdp=NULL; return 0; } \
            SDL_PushGPUComputeUniformData(cmd,0,&c,sizeof c); \
        } \
    } while (0)
    if (f->opaque) {
        struct { float scale, threshold, binary; uint32_t flags; } gr = {1.f,f->reactive_threshold,f->reactive_value,1u|4u|8u};
        SDL_PushGPUComputeUniformData(cmd,1,&gr,sizeof gr);
        SDL_GPUTexture *src[] = { f->opaque,f->color }, *dst[] = { F.autoreactive };
        PASS2(P2_REACTIVE,src,NULL,dst,NULL,NULL,gx,gy);
    }
    {
        uint32_t mx = f->rw>f->rh ? f->rw : f->rh, mips = 0;
        while (mx>1 && mips<12) { mx>>=1; mips++; }
        SpdConstants spd = { mips,sx*sy,{0,0},{f->rw,f->rh} };
        SDL_PushGPUComputeUniformData(cmd,1,&spd,sizeof spd);
        SDL_GPUTexture *src[] = { f->color }, *dst[] = { F.spd,F.spd,F.frame_info };
        uint32_t levels[] = {0,1,0};
        SDL_GPUBuffer *counter[] = { F.spd_counter };
        PASS2(P2_SPD,src,NULL,dst,levels,counter,sx,sy);
    }
    {
        SDL_GPUTexture *src[] = { f->motion,f->depth,f->color,F.frame_info };
        SDL_GPUTexture *dst[] = { motion,F.dil_depth,F.inter16 };
        PASS2(P2_RECONSTRUCT,src,NULL,dst,NULL,depth,gx,gy);
    }
    {
        SDL_GPUTexture *src[] = { motion,F.dil_depth,f->opaque ? F.autoreactive : F.zero8,F.zero8,
                                  previous,f->motion,f->color,f->depth,F.frame_info };
        SDL_GPUTexture *dst[] = { F.reactive_masks,F.prepared };
        PASS2(P2_CLIP,src,depth,dst,NULL,NULL,gx,gy);
    }
    {
        SDL_GPUTexture *src[] = { F.inter16 }, *dst[] = { F.new_locks };
        PASS2(P2_LOCK,src,NULL,dst,NULL,depth,gx,gy);
    }
    {
        SDL_GPUTexture *src[] = { F.frame_info,F.reactive_masks,motion,F.upscaled[prev],F.lock[prev],
                                  F.prepared,F.lut,F.spd,F.luma_hist[prev],f->color };
        SDL_GPUTexture *dst[] = { F.upscaled[next],F.lock[next],F.new_locks,F.luma_hist[next],F.out };
        PASS2(sharpen ? P2_SHARPEN : P2_ACCUMULATE,src,NULL,dst,NULL,NULL,dx,dy);
    }
    if (sharpen) {
        const float lin = exp2f(2.f*fminf(1.f,f->sharpness)-2.f);
        const uint32_t half = f2h(lin);
        uint32_t rcas[4] = {0, half | (half<<16), 0, 0};
        memcpy(&rcas[0],&lin,4);
        SDL_PushGPUComputeUniformData(cmd,1,rcas,sizeof rcas);
        SDL_GPUTexture *src[] = { F.frame_info,F.upscaled[next],f->color }, *dst[] = { F.out };
        PASS2(P2_RCAS,src,NULL,dst,NULL,NULL,(f->dw+15)/16,(f->dh+15)/16);
    }
    #undef PASS2
    SDL_GPUBlitInfo blit = {
        .source={.texture=F.out,.w=f->dw,.h=f->dh}, .destination={.texture=f->dest,.w=f->dw,.h=f->dh},
        .load_op=SDL_GPU_LOADOP_DONT_CARE,.filter=SDL_GPU_FILTER_NEAREST };
    SDL_BlitGPUTexture(cmd,&blit);
    F.frame_index = (F.frame_index+1) % 16;
    F.history_inverted = !!f->inverted;
    F.first = 0;
    *cmdp = cmd;
    return 1;
failed:
    dead = 1;
    fprintf(stderr,"    fsr: 2.3.4 pipeline failure (%s)\n",SDL_GetError());
    *cmdp = cmd;
    return 0;
}
