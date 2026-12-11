// Copyright 2026 Jannik Laugmand Bülow

#include "BibblIR/ir/instruction/class_cast_instruction.h"

#include "BibblIR/ir/basicblock.h"

#include "BibblIR/visitor/visitor.h"

#include "BibblIR/module.h"

#include <cassert>

namespace bibblir {
    Value* ClassCastInstruction::getValue() const {
        return mValue;
    }

    std::vector<std::reference_wrapper<Value*>> ClassCastInstruction::getOperands() {
        return {mValue};
    }

    std::string ClassCastInstruction::identifier() const {
        return std::format("{} {}", mType->getName(), getName(mValueId));
    }

    void ClassCastInstruction::accept(Visitor& visitor) {
        visitor.visit(*this);
    }

    ClassCastInstruction::ClassCastInstruction(BasicBlock* parent, Value* value, ClassType* destType)
        : Instruction(parent->getModule(), parent)
        , mValue(value)
        , mValueId(mModule.getNextValueId()) {
        //TODO: check if cast is legal
        assert(destType->isClassType());
        assert(mValue->getType()->isClassType());
        mType = destType;
    }
}
