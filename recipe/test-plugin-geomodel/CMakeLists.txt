cmake_minimum_required(VERSION 3.20)
project(acts_plugin_geomodel_test CXX)

find_package(Acts CONFIG REQUIRED COMPONENTS Core PluginGeoModel)

add_executable(acts_plugin_geomodel_test main.cpp)
target_link_libraries(acts_plugin_geomodel_test PRIVATE Acts::Core Acts::PluginGeoModel)
