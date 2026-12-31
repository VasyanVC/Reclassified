#ifndef CODBOD_AGENT_ART_H
#define CODBOD_AGENT_ART_H
#include <algorithm>

// White ink and negative-space tailoring in the original 1536 x 1024 pose coordinates.
// Keep the original contour, hand position, foot contact and key anchors for every skin.
static inline int codbod_stance_ink(int skin, int pose, int sx, int sy, int level) {
    const auto magnitude = [](int v){ return v < 0 ? -v : v; };
    constexpr int eye[2][3][2] = {{{326,160},{747,258},{1347,356}},
                                    {{321,577},{747,682},{1350,771}}};
    const int row = skin != 0;
    const int x = sx - eye[row][pose][0], y = sy - eye[row][pose][1];
    if (level < 60) return 146;
    if (skin == 2 && x >= -25 && x <= 7 && y >= -4 && y <= (x < -9 ? 0 : 6))
        return y == -2 && x >= -6 ? 208 : 24;
    if (y < 13 && x >= -48 && x <= 10) {
        if (!skin && y >= -12 && y <= -7 && x < 5) return 250;
        if (skin == 2 && y < -13) return 132;
        return level < 110 ? 165 : 255;
    }

    // Utility sleeve patch, rolled cuffs and vest stitching.
    constexpr int sleeve[2][3][2] = {{{264,210},{684,305},{1284,409}},
                                       {{264,626},{684,730},{1285,832}}};
    const int dx = sx - sleeve[row][pose][0], dy = sy - sleeve[row][pose][1];
    const int a = dx - dy/3, b = dy + dx/3;
    if (skin != 2 && magnitude(a) <= 16 && magnitude(b) <= 13) {
        if (magnitude(a) >= 13 || magnitude(b) >= 10) return 100;
        if (!skin) return (b >= -5 && b < 0 && magnitude(a) < 10) ? 128 : 245;
        return (b >= -6 && b < 5 && magnitude(a) <= 3) ? 244 : 155;
    }
    if (!skin && y >= 66 && y <= 92 && x >= -12 && x <= 10 && magnitude(x + (y-78)/2) < 3)
        return 121;
    if (skin == 2 && y >= 16 && y < (pose == 2 ? 80 : 104)) {
        const int strap = x + 47 + (pose == 0 ? y/3 : pose == 1 ? y*2/3 : y);
        if (strap >= -8 && strap <= 2) return 90;
        if (strap >= -13 && strap <= -10) return 177;
    }
    // Cargo pocket flaps, seams and fasteners.
    constexpr int pocket[2][3][2] = {{{232,343},{670,394},{1164,438}},
                                        {{224,772},{666,818},{1173,877}}};
    const int px = sx-pocket[row][pose][0], py = sy-pocket[row][pose][1];
    const int v = py + (pose ? px/10 : -px/4);
    const int h = px + (pose ? -py/10 : py/4);
    if (magnitude(h)<22 && magnitude(v)<16) {
        if (v >= -6 && v <= -3) return 104;
        if (h*h + v*v < 11) return 80;
        if (!skin && (magnitude(h)>=19 || magnitude(v)>=13)) return 112;
    }
    return level < 110 ? 187 : level < 146 ? 230 : 255;
}
#endif
