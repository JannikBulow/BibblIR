// Copyright 2026 Jannik Laugmand Bülow

#ifndef BIBBLIR_VISITOR_PRINT_VISITOR_H
#define BIBBLIR_VISITOR_PRINT_VISITOR_H

#include "BibblIR/visitor/visitor.h"

#include <ostream>

namespace bibblir {
    class BIBBLIR_EXPORT PrintVisitor : public Visitor {
    public:
        explicit PrintVisitor(std::ostream& stream);

        void visit(Module& module) override;

        void visit(Class& clas) override;
        void visit(ExternalClass& clas) override;
        void visit(Field& field) override;
        void visit(Method& method) override;

        void visit(Function& function) override;

        void visit(ExternalFunction& function) override;

        void visit(BasicBlock& block) override;

        void visit(Argument& arg) override;

        void visit(ConstantBoolean& constant) override;
        void visit(ConstantInt& constant) override;
        void visit(ConstantString& constant) override;

        void visit(ArrayInstruction& instruction) override;
        void visit(BinaryInstruction& instruction) override;
        void visit(BranchInstruction& instruction) override;
        void visit(CallInstruction& instruction) override;
        void visit(ClassCastInstruction& instruction) override;
        void visit(GetElementInstruction& instruction) override;
        void visit(GetMemberInstruction& instruction) override;
        void visit(IntCastInstruction& instruction) override;
        void visit(LoadInstruction& instruction) override;
        void visit(NewInstruction& instruction) override;
        void visit(PhiInstruction& instruction) override;
        void visit(ReturnInstruction& instruction) override;
        void visit(StoreInstruction& instruction) override;
        void visit(StringInstruction& instruction) override;
        void visit(UnaryInstruction& instruction) override;

    private:
        std::ostream& mStream;
    };
}

#endif //BIBBLIR_VISITOR_PRINT_VISITOR_H
