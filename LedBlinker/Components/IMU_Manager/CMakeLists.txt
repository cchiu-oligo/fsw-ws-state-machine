####
# F Prime CMakeLists.txt:
#
# SOURCES: list of source files (to be compiled)
# AUTOCODER_INPUTS: list of files to be passed to the autocoders
# DEPENDS: list of libraries that this module depends on
#
# More information in the F´ CMake API documentation:
# https://fprime.jpl.nasa.gov/latest/docs/reference/api/cmake/API/
#
####

# Module names are derived from the path from the nearest project/library/framework
# root when not specifically overridden by the developer. i.e. The module defined by
# `Ref/SignalGen/CMakeLists.txt` will be named `Ref_SignalGen`.

register_fprime_library(
    AUTOCODER_INPUTS
        "${CMAKE_CURRENT_LIST_DIR}/Types.fpp"
        "${CMAKE_CURRENT_LIST_DIR}/IMU_Manager.fpp"
        "${CMAKE_CURRENT_LIST_DIR}/ImuStateMachine.fpp"
        
    SOURCES
        "${CMAKE_CURRENT_LIST_DIR}/IMU_Manager.cpp"
        "${CMAKE_CURRENT_LIST_DIR}/ImuHelpers.cpp"
    DEPENDS
        Drv
)

### Unit Tests ###
# register_fprime_ut(
#     AUTOCODER_INPUTS
#         "${CMAKE_CURRENT_LIST_DIR}/IMU_Manager.fpp"
#     SOURCES
#         "${CMAKE_CURRENT_LIST_DIR}/test/ut/IMU_ManagerTestMain.cpp"
#         "${CMAKE_CURRENT_LIST_DIR}/test/ut/IMU_ManagerTester.cpp"
#     DEPENDS
#         STest # For rules-based testing
#     UT_AUTO_HELPERS
# )
