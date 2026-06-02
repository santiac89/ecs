set(SDLTTF_VENDORED OFF)

include(FetchContent)
FetchContent_Declare(
    alpaca
    GIT_REPOSITORY https://github.com/p-ranav/alpaca.git
)
FetchContent_MakeAvailable(alpaca)

find_package(SDL3 REQUIRED)
find_package(SDL3_image REQUIRED)
find_package(glm REQUIRED)

add_subdirectory(vendored/SDL_ttf EXCLUDE_FROM_ALL)


# Group source files by category
set(BASE_SOURCES
    base/coordinator.hpp
    base/entity_manager.cpp
    base/component_manager.hpp 
    base/component_array.hpp
    base/system_manager.hpp
    base/texture_manager.hpp
    components/components.cpp
)

set(ENTITY_SOURCES
    entities/player_entity.cpp
    entities/map_entity.cpp
    entities/load_map.cpp
    data/quadtree.hpp
    data/spatial_hash_table.hpp
)

set(SYSTEM_SOURCES
    systems/player/player_controller_system.cpp
    systems/player/item_system.cpp
    systems/enemy/follow_player_system.cpp
    systems/enemy/lookup_player_system.cpp
    systems/enemy/patrol_system.cpp
    systems/rendering/camera_rendering_system.cpp
    systems/rendering/debug_rendering_system.cpp
    systems/rendering/animator_system.cpp
    systems/rendering/camera_focus_system.cpp
    systems/physics/collision_system.cpp
    systems/physics/sat_collision_system.cpp
    systems/physics/collision_resolution_system.cpp
    systems/physics/swept_aabb_collision_system.cpp
    systems/physics/velocity_system.cpp
    systems/support/visible_entities_system.cpp
    systems/support/entities_map_system.cpp
    systems/support/entities_cleanup_system.cpp
    systems/systems_coordinator.cpp
)

add_executable(ecs-game
    main.cpp
    ${BASE_SOURCES}
    ${SYSTEM_SOURCES}
    ${ENTITY_SOURCES})

target_link_libraries(ecs-game PRIVATE SDL3::SDL3)
target_link_libraries(ecs-game PRIVATE glm::glm)
target_link_libraries(ecs-game PRIVATE SDL3_image::SDL3_image)
target_link_libraries(ecs-game PRIVATE alpaca)
target_link_libraries(ecs-game PRIVATE SDL3_ttf::SDL3_ttf)

# Generate launch.json for VSCode if requested
option(GENERATE_VSCODE_CONFIG "Generate VSCode configuration files" OFF)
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
                \"program\": \"${CMAKE_BINARY_DIR}/ecs-game\",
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


