cmake_minimum_required(VERSION 3.16)
project(Pannocorf LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

find_package(Vulkan REQUIRED)

set(GLFW_DIR "D:/glfw-3.5.1.bin.WIN64/glfw-3.5.1.bin.WIN64")

add_executable(Pannocorf
    main.cpp
    src/Core/Engine/Engine.cpp
    src/Render/RenderCore/Render.cpp
    src/Render/VulkanCTX/CtxBase/ctx.cpp
    src/Render/VulkanCTX/CtxMore/swapchainCTX.cpp
    src/Render/VulkanCTX/CtxMore/PipelineCTX.cpp
    src/Render/VulkanCTX/CtxMore/FrameCTX.cpp
    src/Render/Window/Window.cpp
)

target_include_directories(Pannocorf PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${CMAKE_CURRENT_SOURCE_DIR}/src
    ${CMAKE_CURRENT_SOURCE_DIR}/src/Core
    ${CMAKE_CURRENT_SOURCE_DIR}/src/Render
    ${CMAKE_CURRENT_SOURCE_DIR}/src/Render/RenderCore
    ${CMAKE_CURRENT_SOURCE_DIR}/src/Render/VulkanCTX
    ${CMAKE_CURRENT_SOURCE_DIR}/src/Render/VulkanCTX/CtxBase
    ${CMAKE_CURRENT_SOURCE_DIR}/src/Render/VulkanCTX/CtxMore
    ${CMAKE_CURRENT_SOURCE_DIR}/src/Render/Window
    "${GLFW_DIR}/include"
)


target_compile_definitions(Pannocorf PRIVATE GLFW_INCLUDE_VULKAN)

target_link_directories(Pannocorf PRIVATE
    "${GLFW_DIR}/lib-mingw-w64"
)

include(FetchContent)

FetchContent_Declare(
    glm
    GIT_REPOSITORY https://github.com/g-truc/glm.git
    GIT_TAG 1.0.1
)
FetchContent_MakeAvailable(glm)

FetchContent_Declare(
    fetch_vk_bootstrap
    GIT_REPOSITORY https://github.com/charles-lunarg/vk-bootstrap.git
    GIT_TAG v1.4.311
)
FetchContent_MakeAvailable(fetch_vk_bootstrap)

target_link_libraries(Pannocorf PRIVATE
    Vulkan::Vulkan
    glfw3
    glm::glm
    vk-bootstrap::vk-bootstrap
    gdi32
    user32
    shell32
)

target_link_directories(Pannocorf PRIVATE "${CMAKE_SOURCE_DIR}/путь_к_glfw/lib-vc2017")
target_link_libraries(Pannocorf PRIVATE glfw3)
