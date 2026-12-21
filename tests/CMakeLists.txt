include_directories(BEFORE .)
set(UtilsHeader "")
file(REAL_PATH "nv_test_utils.h" UtilsHeader)
add_compile_definitions(USR_UTILS_HEADER="${UtilsHeader}")
add_library(nv_test
    OBJECT
    nv_test.c
    ../src/clib_mem.c
    ../src/clib_threads.c # needed for clib_mem.c
)

function(add_tests_in_directory TestsNamespace)
    file(GLOB TestSources "*.c")
    set(ExpandedSources "")
    list(POP_FRONT ARGV)
    foreach(src IN LISTS ARGV)
        file(REAL_PATH "../../src/${src}" ExpandedSource)
        list(APPEND ExpandedSources ${ExpandedSource})
    endforeach()

    if(ExpandedSources)
        add_library(${TestsNamespace} OBJECT ${ExpandedSources})
    endif()

    foreach(TestSource ${TestSources})
        string(REPLACE ".c" "" TestName ${TestSource})
        string(REGEX REPLACE ".*/" "" TestName ${TestName})

        add_executable(
            ${TestName}
            ${TestSource}
        )
        if(ExpandedSources)
            target_link_libraries(${TestName} nv_test ${TestsNamespace})
        else()
            target_link_libraries(${TestName} nv_test)
        endif()

        add_test(${TestName} ${TestName})
    endforeach()
endfunction()

# add_subdirectory(test_dummy)
add_subdirectory(array)
add_subdirectory(binds)
add_subdirectory(buffer)
add_subdirectory(context)
add_subdirectory(pool)
add_subdirectory(string)
add_subdirectory(unicode)
