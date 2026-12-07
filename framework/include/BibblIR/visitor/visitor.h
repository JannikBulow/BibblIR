// Copyright 2026 Jannik Laugmand Bülow

#ifndef BIBBLIR_VISITOR_VISITOR_H
#define BIBBLIR_VISITOR_VISITOR_H

#include "BibblIR/api.h"

namespace bibblir {
    class Module;

    class Class;
    class ExternalClass;
    class Field;
    class Method;

    class Argument;
    class Function;
    class BasicBlock;
    class ExternalFunction;

    class ConstantBoolean;
    class ConstantInt;
    class ConstantString;

    class ArrayInstruction;
    class BinaryInstruction;
    class BranchInstruction;
    class CallInstruction;
    class ClassCastInstruction;
    class GetElementInstruction;
    class GetMemberInstruction;
    class IntCastInstruction;
    class LoadInstruction;
    class NewInstruction;
    class PhiInstruction;
    class ReturnInstruction;
    class StoreInstruction;
    class StringInstruction;
    class UnaryInstruction;

    class BIBBLIR_EXPORT Visitor {
    public:
        virtual ~Visitor() = default;

        virtual void visit(Module& module) = 0;

        virtual void visit(Class& clas) = 0;
        virtual void visit(ExternalClass& clas) = 0;
        virtual void visit(Field& field) = 0;
        virtual void visit(Method& method) = 0;

        virtual void visit(Function& function) = 0;

        virtual void visit(ExternalFunction& function) = 0;

        virtual void visit(BasicBlock& block) = 0;

        virtual void visit(Argument& arg) = 0;

        virtual void visit(ConstantBoolean& constant) = 0;
        virtual void visit(ConstantInt& constant) = 0;
        virtual void visit(ConstantString& constant) = 0;

        virtual void visit(ArrayInstruction& instruction) = 0;
        virtual void visit(BinaryInstruction& instruction) = 0;
        virtual void visit(BranchInstruction& instruction) = 0;
        virtual void visit(CallInstruction& instruction) = 0;
        virtual void visit(ClassCastInstruction& instruction) = 0;
        virtual void visit(GetElementInstruction& instruction) = 0;
        virtual void visit(GetMemberInstruction& instruction) = 0;
        virtual void visit(IntCastInstruction& instruction) = 0;
        virtual void visit(LoadInstruction& instruction) = 0;
        virtual void visit(NewInstruction& instruction) = 0;
        virtual void visit(PhiInstruction& instruction) = 0;
        virtual void visit(ReturnInstruction& instruction) = 0;
        virtual void visit(StoreInstruction& instruction) = 0;
        virtual void visit(StringInstruction& instruction) = 0;
        virtual void visit(UnaryInstruction& instruction) = 0;
    };
}

#endif // BIBBLIR_VISITOR_VISITOR_H
