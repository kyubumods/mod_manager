# mod_manager, built against a Kyubu checkout: cmake -S <kyubu> -B build -DKYUBU_MODS=<this folder> (README.md).
if(CMAKE_SOURCE_DIR STREQUAL CMAKE_CURRENT_SOURCE_DIR)
  message(FATAL_ERROR "Build this mod through a Kyubu checkout: cmake -S <kyubu> -B build -DKYUBU_MODS=${CMAKE_CURRENT_SOURCE_DIR}")
endif()
kyubu_native_mod(gameplay-mods ${CMAKE_CURRENT_SOURCE_DIR} mod_manager mod_manager/src/main.cpp mod_manager/src/plan.cpp ${CMAKE_SOURCE_DIR}/loader/src/mods/semver.cpp ${CMAKE_SOURCE_DIR}/loader/src/core/sha256.cpp)
target_include_directories(mod_manager PRIVATE ${CMAKE_SOURCE_DIR}/loader/src)
target_link_libraries(mod_manager PRIVATE shell32 winhttp monocypher miniz)
target_include_directories(mod_manager PRIVATE ${TP}/json ${TP}/monocypher)
# The fixture catalog is signed with tests/fixtures/catalog-src/test.key, so replays and tests need KYUBU_MM_TEST_KEY (mod_manager/src/keys.h).
# Release guard: a release configure must say -DKYUBU_RELEASE=ON -DKYUBU_MM_TEST_KEY=OFF, or it stops here.
# `kcat release` and scripts/package.py also refuse a DLL that holds the test key's bytes.
option(KYUBU_RELEASE "Configure for a release: the test public key must be off" OFF)
option(KYUBU_MM_TEST_KEY "ModManager also trusts the fixture catalog's test public key" ON)
if(KYUBU_MM_TEST_KEY)
  if(KYUBU_RELEASE)
    message(FATAL_ERROR "KYUBU_RELEASE is on but KYUBU_MM_TEST_KEY is on too: configure with -DKYUBU_MM_TEST_KEY=OFF so ModManager does not trust the test key")
  endif()
  target_compile_definitions(mod_manager PRIVATE KYUBU_MM_TEST_KEY)
endif()

# The unit tests (ctest names mod_manager_test_*), one program per file: the pure parts of the mod, the catalog
# ones on Kyubu's fixture catalog (tests/fixtures/catalog of the Kyubu checkout), which is why they need
# KYUBU_MM_TEST_KEY.
if(KYUBU_BUILD_TESTS)
  file(GLOB MM_TESTS CONFIGURE_DEPENDS ${CMAKE_CURRENT_SOURCE_DIR}/tests/test_*.cpp)
  foreach(src IN LISTS MM_TESTS)
    get_filename_component(name ${src} NAME_WE)
    set(t mod_manager_${name})
    add_executable(${t} ${src} ${CMAKE_CURRENT_SOURCE_DIR}/mod_manager/src/plan.cpp
      ${CMAKE_SOURCE_DIR}/loader/src/mods/semver.cpp ${CMAKE_SOURCE_DIR}/loader/src/core/sha256.cpp)
    target_include_directories(${t} PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/mod_manager/src ${CMAKE_SOURCE_DIR}/loader/src
      ${TP}/doctest ${TP}/json ${TP}/monocypher)
    target_compile_definitions(${t} PRIVATE KYUBU_MM_TEST_KEY MM_FIXTURE_DIR="${CMAKE_SOURCE_DIR}/tests/fixtures/catalog")
    target_link_libraries(${t} PRIVATE monocypher miniz shell32 winhttp ${KYUBU_STATIC_LINK})
    add_test(NAME ${t} COMMAND ${t} WORKING_DIRECTORY ${CMAKE_SOURCE_DIR})   # paths into tests/fixtures/
  endforeach()
endif()
