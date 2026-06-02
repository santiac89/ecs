include(FetchContent)
FetchContent_Declare(
    alpaca
    GIT_REPOSITORY https://github.com/p-ranav/alpaca.git
)
FetchContent_MakeAvailable(alpaca)

find_package(SDL3 REQUIRED)
find_package(SDL3_image REQUIRED)
find_package(OpenGL REQUIRED)

# Group source files by category
set(BASE_SOURCES
    main.cpp
    ui/main_window.cpp
    ui/colors.cpp
    ui/map_editor.cpp
    ui/tileset_toolbar.cpp
    ui/new_map_modal.cpp
    ui/toolbar.cpp
    utils/texture_manager.hpp
    utils/image_loader.cpp
)

set(IMGUI_SOURCES
    imgui-docking/backends/imgui_impl_sdl3.cpp
    imgui-docking/backends/imgui_impl_opengl3.cpp
    imgui-docking/imgui_demo.cpp
    imgui-docking/imgui_draw.cpp
    imgui-docking/imgui_tables.cpp
    imgui-docking/imgui_widgets.cpp
    imgui-docking/imgui.cpp
    imgui-docking/misc/cpp/imgui_stdlib.cpp
)

add_executable(ecs-editor 
    ${IMGUI_SOURCES}
    ${BASE_SOURCES}
)

target_include_directories(ecs-editor PRIVATE imgui-docking)
target_include_directories(ecs-editor PRIVATE imgui-docking/backends)

target_link_libraries(ecs-editor PRIVATE SDL3::SDL3)
target_link_libraries(ecs-editor PRIVATE SDL3_image::SDL3_image)
target_link_libraries(ecs-editor PRIVATE OpenGL::GL)
target_link_libraries(ecs-editor PRIVATE alpaca)

# Generate launch.json for VSCode if requested
option(GENERATE_VSCODE_CONFIG "Generate VSCode configuration files" ON)
if(GENERATE_VSCODE_CONFIG)
    file(WRITE ${CMAKE_SOURCE_DIR}/.vscode/launch.json
    "{
        \"version\": \"0.2.0\",
        \"configurations\": [
            {
                \"name\": \"Debug\",
                \"type\": \"cppdbg\",
                \"request\": \"launch\",
                \"preLaunchTask\": \"build\",
                \"program\": \"${CMAKE_BINARY_DIR}/ecs-editor\",
                \"args\": [],
                \"stopAtEntry\": false,
                \"cwd\": \"${CMAKE_SOURCE_DIR}\",
                \"environment\": [],
                \"externalConsole\": false,
                \"MIMode\": \"lldb\"
            }
        ]
    }")

    file(WRITE ${CMAKE_SOURCE_DIR}/.vscode/tasks.json
    "{
        \"version\": \"2.0.0\",
        \"tasks\": [
            {
                \"label\": \"clean-build\",
                \"type\": \"shell\",
                \"command\": \"make -C ./build clean && make -C ./build\",
                \"group\": {
                    \"kind\": \"build\",
                    \"isDefault\": true
                },
                \"presentation\": {
                    \"echo\": true,
                    \"reveal\": \"always\",
                    \"focus\": false,
                    \"panel\": \"shared\"
                },
                \"problemMatcher\": [\"$gcc\"]
            },
            {
                \"label\": \"build\",
                \"type\": \"shell\",
                \"command\": \"make -C ./build\",
                \"group\": {
                    \"kind\": \"build\",
                    \"isDefault\": true
                },
                \"presentation\": {
                    \"echo\": true,
                    \"reveal\": \"always\",
                    \"focus\": false,
                    \"panel\": \"shared\"
                },
                \"problemMatcher\": [\"$gcc\"]
            },
            {
                \"label\": \"clean\",
                \"type\": \"shell\",
                \"command\": \"make clean\",
                \"group\": \"build\"
            }
        ]
    }")
endif()


