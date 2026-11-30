execute_process(
    COMMAND "${CMAKE_COMMAND}" --build "${BUILD_DIR}" --target AMRNoFACCompileProbe --config "${CONFIG}"
    RESULT_VARIABLE result
    OUTPUT_VARIABLE output
    ERROR_VARIABLE error)
if(result EQUAL 0)
    message(FATAL_ERROR "AMR Solve unexpectedly compiled without FAC; replace this check with a numerical regression.")
endif()
string(CONCAT diagnostic "${output}" "${error}")
if(NOT diagnostic MATCHES "CartAMR Solve requires HYPRE SStruct FAC support")
    message(FATAL_ERROR "AMR compilation failed without the capability diagnostic:\n${diagnostic}")
endif()
message(STATUS "AMR Solve reports the missing FAC capability.")
