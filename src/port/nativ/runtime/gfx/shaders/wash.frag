#version 450
layout(set=2,binding=0) uniform sampler2D currentFrame;
layout(set=2,binding=1) uniform sampler2D lastFrame;
layout(location=0) flat in float side;
layout(location=1) flat in int cone;
layout(location=2) flat in vec2 streak;
layout(location=0) out vec4 color;
void main() {
    ivec2 p=ivec2(gl_FragCoord.xy);
    color=texelFetch(currentFrame,p,0);
    float x=(gl_FragCoord.x/float(textureSize(currentFrame,0).x))-.5;
    vec2 uv=gl_FragCoord.xy/vec2(textureSize(currentFrame,0));
    if((cone&1)!=0 && uv.y>.48 && abs(x)<(uv.y-.48)*1.7+.065 && !(uv.y>.86 && uv.x>.80)) {
        vec4 old=texelFetch(lastFrame,p,0);
        vec3 d=color.rgb-old.rgb;
        if(d.r>.045 && d.g>.025 && d.r>d.b+.012) color=old;
    }
    vec2 offset=(uv-vec2(.5,.49))*vec2(float(textureSize(currentFrame,0).x)/float(textureSize(currentFrame,0).y),1);
    float along=dot(streak,offset);
    float across=abs(dot(vec2(-streak.y,streak.x),offset));
    if(along>.012 && across<.24+1.50*along) {
        vec3 old=texelFetch(lastFrame,p,0).rgb;
        vec3 d=color.rgb-old;
        float weight=smoothstep(.008,.04,d.r-d.b)*smoothstep(.008,.034,d.g);
        float feather=1.-smoothstep(.10+.78*along,.24+1.50*along,across);
        weight*=feather*smoothstep(.012,.065,along);
        color.rgb=mix(color.rgb,old,weight);
    }
    if(side!=0.0 && side*x>-.035) {
        vec4 old=texelFetch(lastFrame,p,0);
        vec3 d=color.rgb-old.rgb;
        if(d.r>.022 && d.g>.018 && d.b>.008 && d.r>=d.b)
            color=old;
    }
    // The corner alpha is private to the CoD window history. The display reads RGB.
    if((cone&(1<<16))!=0 && all(equal(p,ivec2(0)))) color.a=float((cone>>8)&255)/255.0;
}
