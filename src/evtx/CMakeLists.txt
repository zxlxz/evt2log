
aux_source_directory(. SRC)
add_library(evtx ${SRC})

target_link_libraries(evtx wevtapi)
target_link_libraries(evtx sfc)
