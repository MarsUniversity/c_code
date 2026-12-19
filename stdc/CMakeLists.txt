
list(APPEND apps
    x-macro
    time
    signals
    colors
    linked_list
    udp
    daemon
    free_list
    free_list_generic
    constr_destr
)

foreach(name ${apps})
    add_executable(${name} ${name}.c)
    # target_link_libraries(${name} ${PROJECT_NAME})
endforeach()
