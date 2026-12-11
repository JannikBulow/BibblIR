// Copyright 2026 Jannik Laugmand Bülow

#include "BibblIR/ir/class.h"

#include "BibblIR/type/class_type.h"

#include "BibblIR/visitor/visitor.h"

#include "BibblIR/module.h"

#include <cassert>

namespace bibblir {
    Class* Class::Create(Module& module, std::string name, AbstractClass* superClass) {
        Class* clas = new Class(module, std::move(name), superClass);
        module.insertGlobal(GlobalPtr(clas));
        return clas;
    }

    const std::vector<FieldPtr>& Class::getFields() const {
        return mFields;
    }

    Field* Class::getField(std::string_view name) const {
        for (const auto& field : mFields) {
            if (field->mName == name) {
                return field.get();
            }
        }
        return nullptr;
    }

    Field* Class::addField(Type* type, std::string name) {
        if (Field* field = getField(name)) {
            assert(field->getType() == type);
            return field;
        }

        mFields.emplace_back(new Field(this, type, std::move(name)));
        return mFields.back().get();
    }

    const std::vector<MethodPtr>& Class::getMethods() const {
        return mMethods;
    }

    Method* Class::getMethod(std::string_view name) const {
        for (const auto& method : mMethods) {
            if (method->mName == name) {
                return method.get();
            }
        }
        return nullptr;
    }

    Method* Class::addMethod(FunctionType* type, std::string name, Value* impl) {
        if (Method* method = getMethod(name)) {
            assert(method->getType() == type);
            assert(method->mImpl == impl);
            return method;
        }

        mMethods.emplace_back(new Method(this, type, std::move(name), impl));
        return mMethods.back().get();
    }

    std::string_view Class::getModuleName() const {
        return mModule.getName();
    }

    std::string_view Class::getName() const {
        return mName;
    }

    AbstractClass* Class::getSuperClass() const {
        return mSuperClass;
    }

    std::string Class::identifier() const {
        return mName;
    }

    void Class::accept(Visitor& visitor) {
        visitor.visit(*this);
    }

    Class::Class(Module& module, std::string name, AbstractClass* superClass)
        : AbstractClass(module)
        , mName(std::move(name))
        , mSuperClass(superClass) {
        mType = Type::GetClassType(module.getName(), mName, mSuperClass ? static_cast<ClassType*>(mSuperClass->getType()) : nullptr);
    }
}
