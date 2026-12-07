# Tau used across shared libraries: host exe -> tau shared lib -> several test libs.
add_library(TauShared SHARED tau_shared.c)
target_link_libraries(TauShared PUBLIC Tau)
target_compile_definitions(TauShared PRIVATE TAU_SHARED_BUILD)
target_compile_definitions(TauShared INTERFACE TAU_SHARED)

add_library(TauSharedTestA SHARED test_a.c)
target_link_libraries(TauSharedTestA PRIVATE TauShared)
add_library(TauSharedTestB SHARED test_b.cpp)
target_link_libraries(TauSharedTestB PRIVATE TauShared)
add_library(TauSharedTestFail SHARED test_b.cpp)
target_link_libraries(TauSharedTestFail PRIVATE TauShared)
target_compile_definitions(TauSharedTestFail PRIVATE TAU_SHARED_TEST_FAIL)

add_executable(TauSharedHost host.c)
target_link_libraries(TauSharedHost PRIVATE TauShared)
if(UNIX)
    target_link_libraries(TauSharedHost PRIVATE ${CMAKE_DL_LIBS})
endif()

# Test libs are only loaded at runtime, so make sure they are built with the host.
add_dependencies(TauSharedHost TauSharedTestA TauSharedTestB TauSharedTestFail)

add_test(NAME TauSharedAll
    COMMAND TauSharedHost $<TARGET_FILE:TauSharedTestA> $<TARGET_FILE:TauSharedTestB> --no-color)
set_tests_properties(TauSharedAll PROPERTIES PASS_REGULAR_EXPRESSION "SharedA.passes.*FixtureB.fixture")

add_test(NAME TauSharedFailPropagates
    COMMAND TauSharedHost $<TARGET_FILE:TauSharedTestA> $<TARGET_FILE:TauSharedTestFail> --no-color)
set_tests_properties(TauSharedFailPropagates PROPERTIES WILL_FAIL TRUE)
