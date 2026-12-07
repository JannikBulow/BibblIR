// Copyright 2026 Jannik Laugmand Bülow

#include "BibblIR/type/array_type.h"
#include "BibblIR/type/boolean_type.h"
#include "BibblIR/type/class_type.h"
#include "BibblIR/type/float_type.h"
#include "BibblIR/type/function_type.h"
#include "BibblIR/type/handle_type.h"
#include "BibblIR/type/integer_type.h"
#include "BibblIR/type/string_type.h"
#include "BibblIR/type/type.h"
#include "BibblIR/type/void_type.h"

#include <functional>
#include <memory>
#include <vector>

namespace bibblir {
    std::vector<std::unique_ptr<Type>> types;

    template<class T, auto Predicate, auto Make, class... Args>
    constexpr Type* GetType(Args&&... args) {
        for (const auto& type : types) {
            if (T* targetType = dynamic_cast<T*>(type.get())) {
                if (Predicate(targetType, std::forward<Args>(args)...)) {
                    return targetType;
                }
            }
        }

        types.push_back(Make(std::forward<Args>(args)...));
        return types.back().get();
    }

    template<class T>
    constexpr Type* GetType() {
        return GetType<
            T,
            [](T* value) { return true; },
            [] { return std::make_unique<T>(); }
        >();
    }

    Type* Type::GetVoidType() {
        return GetType<VoidType>();
    }

    Type* Type::GetHandleType() {
        return GetType<HandleType>();
    }

    Type* Type::GetIntegerType(int bytes) {
        return GetType<
            IntegerType,
            [](IntegerType* value, int bytes) { return value->getSizeInBytes() == bytes; },
            [](int bytes) { return std::make_unique<IntegerType>(bytes); }
        >(bytes);
    }

    Type* Type::GetFloatType(int bytes) {
        return GetType<
            FloatType,
            [](FloatType* value, int bytes) { return value->getSizeInBytes() == bytes; },
            [](int bytes) { return std::make_unique<FloatType>(bytes); }
        >(bytes);
    }

    Type* Type::GetBooleanType() {
        return GetType<BooleanType>();
    }

    Type* Type::GetFunctionType(Type* returnType, const std::vector<Type*>& argumentTypes) {
        return GetType<
            FunctionType,
            [](FunctionType* value, Type* returnType, const std::vector<Type*>& argumentTypes) {
                return value->getReturnType() == returnType && value->getArgumentTypes() == argumentTypes;
            },
            [](Type* returnType, const std::vector<Type*>& argumentTypes) {
                return std::make_unique<FunctionType>(returnType, argumentTypes);
            }
        >(returnType, argumentTypes);
    }

    Type* Type::GetArrayType(Type* elementType) {
        return GetType<
            ArrayType,
            [](ArrayType* value, Type* elementType) { return value->getElementType() == elementType; },
            [](Type* elementType) { return std::make_unique<ArrayType>(elementType); }
        >(elementType);
    }

    Type* Type::GetClassType(std::string moduleName, std::string name, ClassType* baseType) {
        return GetType<
            ClassType,
            [](ClassType* value, const std::string& moduleName, const std::string& name, ClassType* baseType) {
                return value->getModuleName() == moduleName && value->getClassName() == name && value->getBaseType() == baseType;
            },
            [](std::string moduleName, std::string name, ClassType* baseType) {
                return std::make_unique<ClassType>(std::move(moduleName), std::move(name), baseType);
            }
        >(std::move(moduleName), std::move(name), baseType);
    }

    Type* Type::GetStringType() {
        return GetType<StringType>();
    }
}
