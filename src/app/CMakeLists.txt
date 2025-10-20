
include_directories(..)

aux_source_directory(. SRC)
add_executable(evt2log ${SRC})

target_link_libraries(evt2log evtx)
