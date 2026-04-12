# CMakeList.txt: проект CMake для AntivirusClient; включите исходный код и определения,
# укажите здесь логику для конкретного проекта.
#
cmake_minimum_required (VERSION 3.10)

add_definitions(-D_UNICODE -DUNICODE)


set(SOURCES AntivirusClient.cpp)
# Включение горячей перезагрузки для компиляторов MSVC, если поддерживается.
if (POLICY CMP0141)
  cmake_policy(SET CMP0141 NEW)
  set(CMAKE_MSVC_DEBUG_INFORMATION_FORMAT "$<IF:$<AND:$<C_COMPILER_ID:MSVC>,$<CXX_COMPILER_ID:MSVC>>,$<$<CONFIG:Debug,RelWithDebInfo>:EditAndContinue>,$<$<CONFIG:Debug,RelWithDebInfo>:ProgramDatabase>>")
endif()

project ("AntivirusClient")

# Добавьте источник в исполняемый файл этого проекта.
add_executable (AntivirusClient WIN32 "AntivirusClient.cpp" "Tray.h" "Tray.cpp")

if (CMAKE_VERSION VERSION_GREATER 3.12)
  set_property(TARGET AntivirusClient PROPERTY CXX_STANDARD 20)
endif()

# TODO: Добавьте тесты и целевые объекты, если это необходимо.
target_link_libraries(${PROJECT_NAME} user32 shell32 gdi32)