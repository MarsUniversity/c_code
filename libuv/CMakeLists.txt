
list(APPEND apps
    test
    tcp-echo-server
)

find_package(libuv REQUIRED)

foreach(name ${apps})
    add_executable(${name} ${name}.c)
    target_link_libraries(${name} libuv::uv)
endforeach()