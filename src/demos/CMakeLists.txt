### Lower Level CMake Script for DryPhys Demos ###
cmake_minimum_required(VERSION 3.20.0)
project(DryPhysDemos VERSION 1.0.0)

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${DryPhys_BINARY_DIR}/bin/demos)

## CyberCity Demo ##
set(CYBERCITY_SOURCE cybercity/main.cpp
                     cybercity/ai.cpp
                     cybercity/scenes/sceneMenu.cpp
                     cybercity/scenes/scenePlay.cpp
                     cybercity/states/playerStates.cpp
                     cybercity/states/states.cpp)

add_executable(cyberCity ${CYBERCITY_SOURCE})
target_include_directories(cyberCity PRIVATE ${DryPhys_SOURCE_DIR}/src/demos)
target_link_libraries(cyberCity PRIVATE engine2d_gui)
set_target_properties(cyberCity PROPERTIES COMPILE_DEFINITIONS USE_IMGUI)
set_target_properties(
    cyberCity
    PROPERTIES 
    INSTALL_RPATH 
    "${CMAKE_INSTALL_RPATH};${CMAKE_INSTALL_PREFIX}/lib;${FREETYPE_INCLUDE_DIRS}")

set(CYBERCITY_CONFIG_FILES CP-Assets.txt
                           CP-Level1.txt
                           CP-Level2.txt
                           CP-Level3.txt)

foreach (FILE ${CYBERCITY_CONFIG_FILES})
    configure_file(cybercity/config/${FILE} ${DryPhys_BINARY_DIR}/etc/${FILE})
endforeach()

## Geometry Waves Demo ##
set(GEOMETRYWAVES_SOURCE geometryWaves/main.cpp
                         geometryWaves/scenes/scenePlay.cpp)

add_executable(geometryWaves ${GEOMETRYWAVES_SOURCE})
target_include_directories(geometryWaves PRIVATE ${DryPhys_SOURCE_DIR}/src/demos)
target_link_libraries(geometryWaves PRIVATE engine2d)

configure_file(geometryWaves/config/GW-Config.txt ${DryPhys_BINARY_DIR}/etc/GW-Config.txt)

## Light Cycle Demo ##
set(LIGHTCYCLE_SOURCE lightCycle/main.cpp
                      lightCycle/ai.cpp
                      lightCycle/scenes/scenePlay.cpp)

add_executable(lightCycle ${LIGHTCYCLE_SOURCE})
target_include_directories(lightCycle PRIVATE ${DryPhys_SOURCE_DIR}/src/demos)
target_link_libraries(lightCycle PRIVATE engine2d)

configure_file(lightCycle/config/LC-Config.txt ${DryPhys_BINARY_DIR}/etc/LC-Config.txt)

## Shape Watcher Demo ##
set(SHAPEWATCHER_SOURCE shapeWatcher/main.cpp
                        shapeWatcher/scenes/scenePlay.cpp)

add_executable(shapeWatcher ${SHAPEWATCHER_SOURCE})
target_include_directories(shapeWatcher PRIVATE ${DryPhys_SOURCE_DIR}/src/demos)
target_link_libraries(shapeWatcher PRIVATE engine2d)

configure_file(shapeWatcher/config/SW-Config.txt ${DryPhys_BINARY_DIR}/etc/SW-Config.txt)

## SpaceShooter Demo ##
# set(SPACESHOOTER_SOURCE src/demos/spaceShooter/main.cpp
#                         src/demos/spaceShooter/scenes/sceneSpace.cpp)

# add_executable(spaceShooter ${SPACESHOOTER_SOURCE})
# target_include_directories(spaceShooter PRIVATE ${PROJECT_SOURCE_DIR}/src/demos)
# target_link_libraries(spaceShooter PRIVATE engine2d_gui)
# set_target_properties(spaceShooter PROPERTIES COMPILE_DEFINITIONS USE_IMGUI)

# add_executable(spriteSheetMaker src/demos/spaceShooter/assets/spriteSheetMaker.cpp)
# target_include_directories(spriteSheetMaker PRIVATE ${PROJECT_SOURCE_DIR}/src/demos)
# target_link_libraries(spriteSheetMaker PRIVATE engine2d_gui)
# set_target_properties(spriteSheetMaker PROPERTIES COMPILE_DEFINITIONS USE_IMGUI)

# set(SPACESHOOTER_CONFIG_FILES SS-Config.txt)

# foreach (FILE ${SPACESHOOTER_CONFIG_FILES})
#     configure_file(src/demos/spaceShooter/config/${FILE} ${PROJECT_BINARY_DIR}/etc/${FILE})
# endforeach()

## Samples ##
set(LIGHTINGSYSTEM_SOURCE samples/lightingSystem/main.cpp)

add_executable(lightingSystem ${LIGHTINGSYSTEM_SOURCE})
target_include_directories(lightingSystem PRIVATE ${DryPhys_SOURCE_DIR}/src/demos/samples)
target_link_libraries(lightingSystem PRIVATE ImGui-SFML::ImGui-SFML)

set(PARTICLESYSTEM_SOURCE samples/particleSystem/main.cpp
                          samples/particleSystem/particleSystem.cpp)

add_executable(particleSystem ${PARTICLESYSTEM_SOURCE})
target_include_directories(particleSystem PRIVATE ${DryPhys_SOURCE_DIR}/src/demos/samples)
target_link_libraries(particleSystem PRIVATE ImGui-SFML::ImGui-SFML dryphys)

## GLFW ##
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${DryPhys_BINARY_DIR}/bin/demos/learnOpenGL)

set(LEARNOPENGL_EXAMPLES learnOpenGL/GettingStarted/Part1/GettingStarted01_01.cpp
                         learnOpenGL/GettingStarted/Part1/GettingStarted01_02.cpp
                         learnOpenGL/GettingStarted/Part2/GettingStarted02_01.cpp
                         learnOpenGL/GettingStarted/Part2/GettingStarted02_02.cpp
                         learnOpenGL/GettingStarted/Part3/GettingStarted03_01.cpp
                         learnOpenGL/GettingStarted/Part3/GettingStarted03_02.cpp
                         learnOpenGL/GettingStarted/Part4/GettingStarted04_01.cpp
                         learnOpenGL/GettingStarted/Part4/GettingStarted04_02.cpp
                         learnOpenGL/GettingStarted/Part5/GettingStarted05_01.cpp
                         learnOpenGL/GettingStarted/Part6/GettingStarted06_01.cpp
                         learnOpenGL/GettingStarted/Part6/GettingStarted06_02.cpp
                         learnOpenGL/GettingStarted/Part6/GettingStarted06_03.cpp
                         learnOpenGL/GettingStarted/Part7/GettingStarted07_01.cpp
                         learnOpenGL/GettingStarted/Part7/GettingStarted07_02.cpp
                         learnOpenGL/GettingStarted/Part7/GettingStarted07_03.cpp
                         learnOpenGL/GettingStarted/Part7/GettingStarted07_04.cpp
                         learnOpenGL/Lighting/Part1/Lighting01_01.cpp
                         learnOpenGL/Lighting/Part2/Lighting02_01.cpp
                         learnOpenGL/Lighting/Part2/Lighting02_02.cpp
                         learnOpenGL/Lighting/Part3/Lighting03_01.cpp)

foreach (FILE ${LEARNOPENGL_EXAMPLES})
    get_filename_component(example ${FILE} NAME_WE)

    add_executable(${example} ${FILE} learnOpenGL/learnOpenGL.cpp)
    target_include_directories(${example} PRIVATE ${DryPhys_SOURCE_DIR}/src/demos)
    target_link_libraries(${example} PRIVATE glfw partitionEngine "-framework opengl")
endforeach()

configure_file(learnOpenGL/config/GL-Config.txt ${DryPhys_BINARY_DIR}/etc/GL-Config.txt)

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${DryPhys_BINARY_DIR}/bin)
