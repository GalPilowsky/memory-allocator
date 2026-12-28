# Custom C99 Memory Allocator Visualizer

A from-scratch **1024-byte heap allocator** (`my_malloc` / `my_free`) written in **C99**, paired with an interactive **SDL2** visualizer compiled to **WebAssembly** via **Emscripten**.

<img width="1362" height="634" alt="image" src="https://github.com/user-attachments/assets/e7f1980f-e758-4663-9961-e79654425139" />


<h1 align="center"><a href="https://galpilowsky.github.io/memory-allocator/">Try Live Demo</a></h3>

## Features

- **Intrusive block headers** stored directly inside the contiguous `uint8_t heap[1024]` buffer
- **16-byte payload alignment** 
- **First-Fit & Best-Fit** allocation strategies, toggleable
- **Block splitting & coalescing**
- **Live SDL2 visualizer**

## Controls

| Action | Input |
| :--- | :--- |
| Allocate 16 / 32 / 64 / 128 / 256 B | Keys `1`–`5` or buttons |
| Free & coalesce a block | Left-click any **blue** allocated block |
| Toggle First-Fit / Best-Fit | `Tab` or **Switch Mode** button |
| Reset heap | `R` or **Reset** button |

## Build & Run

### Desktop (SDL2)

```bash
brew install sdl2   # macOS
make
./memory_allocator
