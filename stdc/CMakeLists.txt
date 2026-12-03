
list(APPEND apps
    x-macro
    time
    signals
    colors
    linked_list
    udp
    daemon
)

foreach(name ${apps})
    add_executable(${name} ${name}.c)
    # target_link_libraries(${name} ${PROJECT_NAME})
endforeach()
