#include <stdio.h>
#include "app.h"
#include "allocator.h"

#ifdef __EMSCRIPTEN__
#include <emscripten.h>

static AppState *g_state = NULL;
static char g_stats[256];

EMSCRIPTEN_KEEPALIVE
void web_alloc(int bytes) {
    if (!g_state) return;
    my_malloc(&g_state->allocator, (size_t)bytes);
}

EMSCRIPTEN_KEEPALIVE
void web_switch_strategy(void) {
    if (!g_state) return;
    switch_strategy(&g_state->allocator);
}

EMSCRIPTEN_KEEPALIVE
void web_reset(void) {
    if (!g_state) return;
    alloc_init(&g_state->allocator);
    snprintf(g_state->allocator.last_event,
             sizeof(g_state->allocator.last_event), "Heap reset");
}

EMSCRIPTEN_KEEPALIVE
void web_double_free_demo(void) {
    if (!g_state) return;
    void *p = my_malloc(&g_state->allocator, 32);
    if (!p) return;
    my_free(&g_state->allocator, p);
    my_free(&g_state->allocator, p); // intentionally triggers double-free guard
}

EMSCRIPTEN_KEEPALIVE
const char *web_get_event(void) {
    return g_state ? g_state->allocator.last_event : "";
}

EMSCRIPTEN_KEEPALIVE
const char *web_get_stats(void) {
    if (!g_state) return "";
    size_t used = 0, free_b = 0, largest = 0;
    int blocks = 0;
    for (BlockHeader *b = g_state->allocator.head; b != NULL; b = b->next) {
        blocks++;
        if (b->is_free) {
            free_b += b->size;
            if (b->size > largest) largest = b->size;
        } else {
            used += b->size;
        }
    }
    const char *strat = (g_state->allocator.strategy == FIT_FIRST) ? "First-Fit" : "Best-Fit";
    snprintf(g_stats, sizeof(g_stats),
             "Strategy: %s  |  Blocks: %d  |  Used: %zu B  |  Free: %zu B  |  Largest Free: %zu B  |  Header: %zu B",
             strat, blocks, used, free_b, largest, sizeof(BlockHeader));
    return g_stats;
}
#endif

int main(int argc, char *argv[]) {
    (void)argc;
    (void)argv;

    AppState state = {0};
    initSDL(&state);

#ifdef __EMSCRIPTEN__
    g_state = &state;
    emscripten_set_main_loop_arg(frameStep, &state, 0, 1);
#else
    while (state.running) {
        frameStep(&state);
    }
#endif

    cleanupSDL(&state);
    return 0;
}