#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "gfx_capture.h"

uint8_t *recomp_mem;
int guest_mem_ranges(uint32_t lo[], uint32_t hi[], int max) {
    (void)lo; (void)hi; (void)max;
    return 0;
}
void gfx_sync_to_guest(void) {}

static void present(void) { gfxcap_present(0, 960, 544, 960, 0); }

static void expect_records(const char *file, const char *expected) {
    FILE *f = fopen(file, "rb");
    assert(f);
    assert(fseek(f, 8, SEEK_SET) == 0);
    for (; *expected; expected += 4) {
        char tag[4];
        uint32_t size;
        assert(fread(tag, 1, 4, f) == 4);
        if (memcmp(tag, expected, 4)) {
            fprintf(stderr, "expected %.4s, got %.4s\n", expected, tag);
            exit(1);
        }
        assert(fread(&size, 4, 1, f) == 1);
        assert(fseek(f, size, SEEK_CUR) == 0);
    }
    assert(fgetc(f) == EOF);
    fclose(f);
}

int main(int argc, char **argv) {
    assert(argc == 2);
    const GfxTarget target = {0};
    const GfxDraw draw = {0};
    if (!strcmp(argv[1], "tail")) {
        gfxcap_scene(&target);
        gfxcap_draw(&draw);
        present();
        gfxcap_draw(&draw);
        present();
        gfxcap_end_scene();
        expect_records("auto.vfc", "SCENDRW2PRESDRW2ENDSDONE");
    } else if (!strcmp(argv[1], "orphan")) {
        gfxcap_scene(&target);
        present();
        present();
        gfxcap_draw(&draw);
        gfxcap_end_scene();
        gfxcap_scene(&target);
        gfxcap_draw(&draw);
        gfxcap_end_scene();
        present();
        expect_records("auto.vfc", "PRESSCENDRW2ENDSPRESDONE");
    } else if (!strcmp(argv[1], "seek")) {
        present();
        gfxcap_scene(&target);
        gfxcap_draw(&draw);
        gfxcap_draw(&draw);
        gfxcap_end_scene();
        present();
        expect_records("auto.vfc", "PRESSCENDRW2DRW2ENDSPRESDONE");
    } else if (!strcmp(argv[1], "bound")) {
        for (int i = 0; i < 6; i++) present();
        expect_records("auto.vfc", "PRESPRESPRESPRESPRESDONE");
    } else if (!strcmp(argv[1], "manual")) {
        gfxcap_scene(&target);
        gfxcap_request();
        present();
        present();
        gfxcap_end_scene();
        gfxcap_scene(&target);
        gfxcap_draw(&draw);
        gfxcap_draw(&draw);
        gfxcap_end_scene();
        present();
        expect_records("capture_1.vfc", "PRESSCENDRW2DRW2ENDSPRESDONE");
        gfxcap_request();
        present();
        gfxcap_scene(&target);
        gfxcap_draw(&draw);
        gfxcap_draw(&draw);
        gfxcap_end_scene();
        present();
        expect_records("capture_4.vfc", "SCENDRW2DRW2ENDSPRESDONE");
    } else {
        return 2;
    }
}

