#version 450
layout(set=0,binding=0) uniform sampler2D currentFrame;
layout(set=0,binding=1) uniform sampler2D lastFrame;
layout(set=1,binding=0,std140) uniform WashHistory { uint mode; } history;
layout(location=0) flat out float side;
layout(location=1) flat out int cone;
layout(location=2) flat out vec2 streak;
vec3 change(vec2 p) {
    return textureLod(currentFrame,p,0).rgb-textureLod(lastFrame,p,0).rgb;
}
// Single-pixel rises occur when a wall slat or a silhouette moves.
vec3 coherentRise(vec2 p, vec2 normal) {
    return min(change(p), min(change(p - normal), change(p + normal)));
}
void main() {
    vec2 p=vec2((gl_VertexIndex<<1)&2,gl_VertexIndex&2);
    gl_Position=vec4(p*2.0-1.0,0,1);
    uint age=history.mode==2u?uint(round(texelFetch(lastFrame,ivec2(0),0).a*255.0)):0u;
    side=0.0;
    cone=0;
    streak=vec2(0);
    if(age>=3u) {
        cone=1<<16;
        return;
    }
    int left=0, right=0;
    for(int i=0;i<11;i++) {
        float y=(float(i)+1.0)/12.0;
        vec3 a=change(vec2(.465,y)), b=change(vec2(.53,y));
        vec3 d=b-a;
        vec3 innerLeft=change(vec2(.30,y)), outerLeft=change(vec2(.15,y));
        vec3 innerRight=change(vec2(.70,y)), outerRight=change(vec2(.85,y));
        if(min(innerRight.g,outerRight.g)>.045 && d.r>.065 && d.g>.05 && d.b>.024 && b.g>.045 && abs(a.g)<.11 && d.r>d.b) right++;
        if(min(innerLeft.g,outerLeft.g)>.045 && d.r<-.065 && d.g<-.05 && d.b<-.024 && a.g>.045 && abs(b.g)<.11 && d.r<d.b) left++;
    }
    // A one-frame fan below the sight widens toward the lower edge.
    cone=1;
    for(int i=0;i<4;i++) {
        float y=.625+.09*float(i), width=.024+.036*float(i);
        vec3 a=change(vec2(.5-width,y)), b=change(vec2(.5+width,y));
        float outside=max(change(vec2(.09,y)).g,change(vec2(.91,y)).g);
        if(min(a.g,b.g)<.075 || min(a.g,b.g)-outside<.060 ||
           min(a.r-a.b,b.r-b.b)<.025) cone=0;
    }
    if(abs(change(vec2(.5,.31)).g)>.075) cone=0;
    // Project rays from the sight to every edge in screen space. Require a
    // transient warm rise at three radii, bounded by darker flanks.
    float best=.070;
    streak=vec2(0);
    vec2 aspect=vec2(float(textureSize(currentFrame,0).y)/float(textureSize(currentFrame,0).x),1);
    for(int k=0;k<48;k++) {
        float angle=float(k)*.130899694;
        vec2 axis=vec2(cos(angle),sin(angle)), normal=vec2(-axis.y,axis.x);
        float extent=.46/max(abs(axis.x)*aspect.x,abs(axis.y));
        float score=1.;
        for(int j=0;j<3;j++) {
            float r=extent*(.33+.25*float(j));
            vec2 uv=vec2(.5,.49)+axis*aspect*r;
            vec3 d=coherentRise(uv,normal*aspect*.010);
            if(d.r<.05 || d.g<.024 || d.r-d.b<.024) {score=0.;break;}
            vec2 off=normal*aspect*(.065+.23*r);
            float flank=max(change(clamp(uv-off,.001,.999)).r,change(clamp(uv+off,.001,.999)).r);
            float ridge=d.r-max(0.,flank);
            if(d.r>.29 && d.g>.20 && d.r-d.b>.14 && ridge>.035) ridge+=.050;
            score=min(score,ridge);
        }
        if(score>best) {best=score;streak=axis;}
    }
    // A very narrow horizontal streak can fall between radial probes during recoil.
    if(streak==vec2(0)) {
        for(int dir=-1;dir<=1;dir+=2) {
            for(int row=0;row<11;row++) {
                float y=.39+.014*float(row);
                int hits=0;
                for(int j=0;j<5;j++) {
                    vec2 at=vec2(.5+float(dir)*(.09+.082*float(j)),y);
                    vec3 d=coherentRise(at,vec2(0,.010));
                    if(d.r<=.055 || d.g<=.026 || d.r-d.b<=.030) continue;
                    float flank=max(change(at+vec2(0,.15)).r,change(at-vec2(0,.15)).r);
                    if(d.r-flank>.044) hits++;
                }
                if(hits>=4) { streak=vec2(float(dir),0.);break; }
            }
            if(streak.x!=0.) break;
        }
    }
    side=right>=7?1.0:left>=7?-1.0:0.0;
    if(history.mode!=0u) {
        uint nextAge=side!=0.0 || cone!=0 || streak!=vec2(0)?age+1u:0u;
        // Keep the cone flag in bit 0, the age in bits 8–15 and the tag in bit 16.
        cone|=(1<<16)|int(nextAge<<8);
    }
}
