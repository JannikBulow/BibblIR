// Copyright 2026 Jannik Laugmand Bülow

#ifndef BIBBLIR_IR_INSTRUCTION_CLASS_CAST_INSTRUCTION_H
#define BIBBLIR_IR_INSTRUCTION_CLASS_CAST_INSTRUCTION_H

#include "BibblIR/ir/instruction.h"

#include "BibblIR/type/class_type.h"

namespace bibblir {
    class ClassCastInstruction : public Instruction {
        friend class CodegenVisitor;
        friend class IRBuilder;
        friend class PrintVisitor;
    public:
        Value* getValue() const;

        std::vector<std::reference_wrapper<Value*>> getOperands() override;

        std::string identifier() const override;

        void accept(Visitor& visitor) override;

    private:
        Value* mValue;
        int mValueId;

        ClassCastInstruction(BasicBlock* parent, Value* value, ClassType* destType);
    };
}

#endif //BIBBLIR_IR_INSTRUCTION_CLASS_CAST_INSTRUCTION_H
