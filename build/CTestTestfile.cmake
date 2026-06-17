# CMake generated Testfile for 
# Source directory: C:/Users/admin/Desktop/project-aip2
# Build directory: C:/Users/admin/Desktop/project-aip2/build
# 
# This file includes the relevant testing commands required for 
# testing this directory and lists subdirectories to be tested as well.
add_test(RpgUnitTests "C:/Users/admin/Desktop/project-aip2/build/rpg_tests.exe")
set_tests_properties(RpgUnitTests PROPERTIES  _BACKTRACE_TRIPLES "C:/Users/admin/Desktop/project-aip2/CMakeLists.txt;47;add_test;C:/Users/admin/Desktop/project-aip2/CMakeLists.txt;0;")
subdirs("_deps/json-build")
subdirs("_deps/doctest-build")
