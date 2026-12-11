# CMakeList.txt: проект CMake для Laba_5; включите исходный код и определения,
# укажите здесь логику для конкретного проекта.
#

# Добавьте источник в исполняемый файл этого проекта.
add_executable (Laba_5 "Laba_5.cpp" "Laba_5.h")

if (CMAKE_VERSION VERSION_GREATER 3.12)
  set_property(TARGET Laba_5 PROPERTY CXX_STANDARD 20)
endif()

# TODO: Добавьте тесты и целевые объекты, если это необходимо.
