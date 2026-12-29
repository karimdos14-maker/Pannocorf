# Pannocorf

A custom game engine written in C++20 and the Vulkan API. Currently in active development.

## Current Features

- Window and surface initialization via GLFW.
- Basic Vulkan initialization using `vk-bootstrap`: instance creation, physical device selection, and logical device creation.
- Modular project structure separated into:
  - `Core` (engine loop, scene);
  - `Window` (window wrapper);
  - `RenderCore` (`VulkanRender`, main render loop);
  - `VulkanCTX/CtxBase` (base Vulkan context);
  - `VulkanCTX/CtxMore` (swapchain, pipeline, frame sync).
- CMake build system (C++20, MinGW-w64) with automatic fetching of `glm` and `vk-bootstrap` via `FetchContent`.

## Tech Stack & Dependencies

- Language: C++20
- Build System: CMake 3.16+, MinGW-w64 (`g++`)
- Graphics API: Vulkan API
- Windowing & Input: GLFW
- Math: glm
- Vulkan Initialization: vk-bootstrap

## Building & Running

```bash
git clone [https://github.com/karimdos14-maker/Pannocorf.git](https://github.com/karimdos14-maker/Pannocorf.git)
cd Pannocorf
cmake -G "MinGW Makefiles" -B build -DCMAKE_BUILD_TYPE=Debug
cmake --build build --target Pannocorf
./build/Pannocorf.exe
```
