cmake_minimum_required(VERSION 3.26)

include(FetchContent)
include(GenerateExportHeader)

FetchContent_Declare(BibbleASM
    GIT_REPOSITORY https://github.com/JannikBulow/BibbleASM
    GIT_TAG master
)
FetchContent_MakeAvailable(BibbleASM)

set(SOURCES
    src/bytecode/utils.cpp

    src/ir/constant/constant_boolean.cpp
    src/ir/constant/constant_int.cpp
    src/ir/constant/constant_string.cpp

    src/ir/instruction/array_instruction.cpp
    src/ir/instruction/binary_instruction.cpp
    src/ir/instruction/branch_instruction.cpp
    src/ir/instruction/call_instruction.cpp
    src/ir/instruction/class_cast_instruction.cpp
    src/ir/instruction/getelement_instruction.cpp
    src/ir/instruction/getmember_instruction.cpp
    src/ir/instruction/int_cast_instruction.cpp
    src/ir/instruction/load_instruction.cpp
    src/ir/instruction/new_instruction.cpp
    src/ir/instruction/phi_instruction.cpp
    src/ir/instruction/return_instruction.cpp
    src/ir/instruction/store_instruction.cpp
    src/ir/instruction/string_instruction.cpp
    src/ir/instruction/unary_instruction.cpp

    src/ir/basicblock.cpp
    src/ir/builder.cpp
    src/ir/class.cpp
    src/ir/external_class.cpp
    src/ir/external_function.cpp
    src/ir/field.cpp
    src/ir/function.cpp
    src/ir/instruction.cpp
    src/ir/method.cpp

    src/pass/ces/critical_edge_split.cpp

    src/pass/cfgc/cfg_canonicalize.cpp

    src/pass/codegen/codegen.cpp

    src/pass/optimizer/constant_folding.cpp
    src/pass/optimizer/peephole.cpp

    src/pass/regalloc/allocator.cpp
    src/pass/regalloc/vreg.cpp

    src/pass/pass_manager.cpp
    src/pass/pass_registry.cpp

    src/type/array_type.cpp
    src/type/boolean_type.cpp
    src/type/class_type.cpp
    src/type/float_type.cpp
    src/type/function_type.cpp
    src/type/handle_type.cpp
    src/type/integer_type.cpp
    src/type/string_type.cpp
    src/type/type.cpp
    src/type/void_type.cpp

    src/visitor/codegen_visitor.cpp
    src/visitor/print_visitor.cpp

    src/module.cpp
)

set(HEADERS
    include/BibblIR/bytecode/utils.h

    include/BibblIR/ir/constant/constant_boolean.h
    include/BibblIR/ir/constant/constant_int.h
    include/BibblIR/ir/constant/constant_string.h

    include/BibblIR/ir/instruction/array_instruction.h
    include/BibblIR/ir/instruction/binary_instruction.h
    include/BibblIR/ir/instruction/branch_instruction.h
    include/BibblIR/ir/instruction/call_instruction.h
    include/BibblIR/ir/instruction/class_cast_instruction.h
    include/BibblIR/ir/instruction/getelement_instruction.h
    include/BibblIR/ir/instruction/getmember_instruction.h
    include/BibblIR/ir/instruction/int_cast_instruction.h
    include/BibblIR/ir/instruction/load_instruction.h
    include/BibblIR/ir/instruction/new_instruction.h
    include/BibblIR/ir/instruction/phi_instruction.h
    include/BibblIR/ir/instruction/return_instruction.h
    include/BibblIR/ir/instruction/store_instruction.h
    include/BibblIR/ir/instruction/string_instruction.h
    include/BibblIR/ir/instruction/unary_instruction.h

    include/BibblIR/ir/abstract_class.h
    include/BibblIR/ir/abstract_function.h
    include/BibblIR/ir/basicblock.h
    include/BibblIR/ir/builder.h
    include/BibblIR/ir/class.h
    include/BibblIR/ir/external_class.h
    include/BibblIR/ir/external_function.h
    include/BibblIR/ir/field.h
    include/BibblIR/ir/function.h
    include/BibblIR/ir/global.h
    include/BibblIR/ir/instruction.h
    include/BibblIR/ir/method.h
    include/BibblIR/ir/value.h

    include/BibblIR/pass/ces/critical_edge_split.h

    include/BibblIR/pass/cfgc/cfg_canonicalize.h

    include/BibblIR/pass/codegen/codegen.h

    include/BibblIR/pass/optimizer/constant_folding.h
    include/BibblIR/pass/optimizer/peephole.h

    include/BibblIR/pass/regalloc/allocator.h
    include/BibblIR/pass/regalloc/vreg.h

    include/BibblIR/pass/pass.h
    include/BibblIR/pass/pass_manager.h
    include/BibblIR/pass/pass_registry.h
    include/BibblIR/pass/property.h

    include/BibblIR/type/array_type.h
    include/BibblIR/type/boolean_type.h
    include/BibblIR/type/class_type.h
    include/BibblIR/type/float_type.h
    include/BibblIR/type/function_type.h
    include/BibblIR/type/handle_type.h
    include/BibblIR/type/integer_type.h
    include/BibblIR/type/string_type.h
    include/BibblIR/type/type.h
    include/BibblIR/type/void_type.h

    include/BibblIR/visitor/codegen_visitor.h
    include/BibblIR/visitor/print_visitor.h
    include/BibblIR/visitor/visitor.h

    include/BibblIR/module.h
)

source_group(TREE ${PROJECT_SOURCE_DIR} FILES ${SOURCES} ${HEADERS})

add_library(BibblIR-framework-shared SHARED ${SOURCES} ${HEADERS})
add_library(BibblIR-framework-static STATIC ${SOURCES} ${HEADERS})

generate_export_header(BibblIR-framework-shared
    EXPORT_FILE_NAME ${CMAKE_CURRENT_BINARY_DIR}/BibblIR/api.h
    EXPORT_MACRO_NAME BIBBLIR_EXPORT
    NO_EXPORT_MACRO_NAME BIBBLIR_NO_EXPORT
    STATIC_DEFINE BIBBLIR_STATIC_DEFINE
)

target_compile_definitions(BibblIR-framework-static PUBLIC BIBBLIR_STATIC_DEFINE)

target_include_directories(BibblIR-framework-shared PUBLIC
    $<BUILD_INTERFACE:${CMAKE_CURRENT_BINARY_DIR}>
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
)

target_include_directories(BibblIR-framework-static PUBLIC
    $<BUILD_INTERFACE:${CMAKE_CURRENT_BINARY_DIR}>
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
)

target_compile_features(BibblIR-framework-shared PUBLIC cxx_std_20)
target_compile_features(BibblIR-framework-static PUBLIC cxx_std_20)

target_link_libraries(BibblIR-framework-shared BibbleASM-framework-shared)
target_link_libraries(BibblIR-framework-static BibbleASM-framework-static)

set_target_properties(BibblIR-framework-shared PROPERTIES
    EXPORT_NAME IR
    OUTPUT_NAME "bibblir"
    VERSION 0.1.0
    SOVERSION 0
)
set_target_properties(BibblIR-framework-static PROPERTIES
    EXPORT_NAME IRStatic
    OUTPUT_NAME "bibblir-aio"
    VERSION 0.1.0
)

install(
    TARGETS BibblIR-framework-shared BibblIR-framework-static
    EXPORT BibblIRTargets
    RUNTIME DESTINATION bin
    LIBRARY DESTINATION lib
    ARCHIVE DESTINATION lib
)

install(
    DIRECTORY include/
    DESTINATION include
)

install(
    EXPORT BibblIRTargets
    FILE BibblIRTargets.cmake
    NAMESPACE Bibble::
    DESTINATION lib/cmake/BibblIR
)