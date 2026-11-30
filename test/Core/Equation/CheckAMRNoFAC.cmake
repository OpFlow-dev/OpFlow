foreach(call_form RANGE 0 5)
    execute_process(
        COMMAND "${CMAKE_COMMAND}" --build "${BUILD_DIR}" --target AMRNoFACCompileProbe${call_form} --config "${CONFIG}"
        RESULT_VARIABLE result
        OUTPUT_VARIABLE output
        ERROR_VARIABLE error)
    if(result EQUAL 0)
        message(FATAL_ERROR "AMR Solve call form ${call_form} unexpectedly compiled without FAC; replace this check with a numerical regression.")
    endif()
    string(CONCAT diagnostic "${output}" "${error}")
    if(NOT diagnostic MATCHES "CartAMR Solve requires HYPRE SStruct FAC support")
        message(FATAL_ERROR "AMR call form ${call_form} compilation failed without the capability diagnostic:\n${diagnostic}")
    endif()
endforeach()
message(STATUS "All AMR Solve call forms report the missing FAC capability.")
