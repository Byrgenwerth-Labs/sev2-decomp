#pragma once

#include "Blackboard/Asura_Blackboard_System.h"
#include "Blueprint/Asura_Blueprint_System.h"
#include "Core/Asura_Any_Expression.h"
#include "Core/Asura_Any_Type.h"

class Asura_Chunk_Stream;
class Asura_GuidAndUserData;

const unsigned int uEXPRESSION_TYPE_CONSTANT = 0x58135E3Cu;
const unsigned int uEXPRESSION_TYPE_BBDVAR = 0x1008691Bu;
const unsigned int uEXPRESSION_TYPE_ABS = 0x47C9BEDAu;
const unsigned int uEXPRESSION_TYPE_LENGTH = 0x21477B7Eu;
const unsigned int uEXPRESSION_TYPE_DISTANCE = 0x8B1D068Du;
const unsigned int uEXPRESSION_TYPE_ANGLE = 0x7C5AC53Bu;
const unsigned int uEXPRESSION_TYPE_NOT = 0x47C9F13Bu;
const unsigned int uEXPRESSION_TYPE_RANDOM = 0x2B4C255Bu;
const unsigned int uEXPRESSION_TYPE_TERNARY = 0xAF151543u;
const unsigned int uEXPRESSION_TYPE_VECTOR = 0x325321DBu;
const unsigned int uEXPRESSION_TYPE_NORMALISE = 0xD19E369Cu;
const unsigned int uEXPRESSION_TYPE_ADD = 0x47C9BF09u;
const unsigned int uEXPRESSION_TYPE_SUBTRACT = 0xFF1E95ACu;
const unsigned int uEXPRESSION_TYPE_MULTIPLY = 0xA0E420BCu;
const unsigned int uEXPRESSION_TYPE_DIVIDE = 0x13DCBD11u;
const unsigned int uEXPRESSION_TYPE_AND = 0x47C9C03Fu;
const unsigned int uEXPRESSION_TYPE_OR = 0x44615A7Bu;
const unsigned int uEXPRESSION_TYPE_EQUIVALENCE = 0xF7D13A10u;
const unsigned int uEXPRESSION_TYPE_INEQUIVALENCE = 0x5B85F9CBu;
const unsigned int uEXPRESSION_TYPE_GREATERTHAN = 0x29228B03u;
const unsigned int uEXPRESSION_TYPE_GREATERTHANEQUALS = 0x9B497C82u;
const unsigned int uEXPRESSION_TYPE_LESSTHAN = 0xF687F552u;
const unsigned int uEXPRESSION_TYPE_LESSTHANEQUALS = 0xB083AF91u;
const unsigned int uEXPRESSION_TYPE_BLANK = 0x7C67DDBCu;
const unsigned int uEXPRESSION_TYPE_ASSIGN = 0x0F49C187u;
const unsigned int uEXPRESSION_TYPE_PROPERTY = 0x3EB9586Du;
const unsigned int uEXPRESSION_TYPE_BPPARAM = 0x09885F67u;






































































// vtable: 0x01930D08
class Asura_Any_Expression_Constant : public Asura_Any_Expression_Node {
public:
    // match: 0x00C7AC40
    virtual unsigned int GetTypeHash() const { return uEXPRESSION_TYPE_CONSTANT; }
    Asura_Any_Expression_Constant();
    virtual ~Asura_Any_Expression_Constant();
    virtual bool Evaluate(Asura_Any_Type &xResult, const Asura_Any_Expression::Context &xContext) const;
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    virtual bool ReadFromChunkStream(Asura_Chunk_Stream &xStream);





    // match: 0x00C7AC80
    virtual bool IsFunction() const { return false; }
    virtual bool IsValid(const Asura_Any_Expression::Context &xContext) const;
    virtual void GetRenderText(char *szRenderText, unsigned int uBufferSize, const Asura_Any_Expression::Context &xContext) const;
private:
    static const unsigned int uCHUNK_VERSION = 0u;
    /* 0x0010 */ Asura_Any_Type m_xValue;
};








































// vtable: 0x01930DF4
class Asura_Any_Expression_BBDVar : public Asura_Any_Expression_Node {
public:
    // match: 0x00C7B2C0
    virtual unsigned int GetTypeHash() const { return uEXPRESSION_TYPE_BBDVAR; }
    Asura_Any_Expression_BBDVar();
    virtual ~Asura_Any_Expression_BBDVar();
    virtual bool Evaluate(Asura_Any_Type &xResult, const Asura_Any_Expression::Context &xContext) const;
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    virtual bool ReadFromChunkStream(Asura_Chunk_Stream &xStream);





    // match: 0x00C7B300
    virtual bool IsFunction() const { return false; }
    virtual bool IsValid(const Asura_Any_Expression::Context &xContext) const;
    bool GetBBDVarValue(Asura_Any_Type &xValue, const Asura_Any_Expression::Context &xContext) const;
    bool SetBBDVarValue(const Asura_Any_Type &xValue, const Asura_Any_Expression::Context &xContext) const;
    void GetBBDVarRef(Asura_Blackboard_Var_Ref &xBBDVar) const;
    virtual void GetRenderText(char *szRenderText, unsigned int uBufferSize, const Asura_Any_Expression::Context &xContext) const;
private:
    static const unsigned int uCHUNK_VERSION = 0u;
    /* 0x0010 */ Asura_Blackboard_Var_Ref m_xBBDVar;
};





























// vtable: 0x01930744
class Asura_Any_Expression_Abs : public Asura_Any_Expression_Node {
public:
    // match: 0x00C741E0
    virtual unsigned int GetTypeHash() const { return uEXPRESSION_TYPE_ABS; }
    // match: 0x00C74220
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const { xStream << uCHUNK_VERSION; }
    // match: 0x00C74280
    virtual bool ReadFromChunkStream(Asura_Chunk_Stream &xStream) { unsigned int uVersion; xStream >> uVersion; ASURA_ASSERT(uVersion == uCHUNK_VERSION, "Chunk error"); return true; }
    static const unsigned int uCHUNK_VERSION = 0u;
    virtual bool Evaluate(Asura_Any_Type &xResult, const Asura_Any_Expression::Context &xContext) const;

    // match: 0x00C74370
    virtual unsigned int GetNumOperands() const { return 1; }
    // match: 0x00C743B0
    virtual bool IsFunction() const { return true; }
    virtual void GetRenderText(char *szRenderText, unsigned int uBufferSize, const Asura_Any_Expression::Context &xContext) const;
};














// vtable: 0x01930858
class Asura_Any_Expression_Length : public Asura_Any_Expression_Node {
public:
    // match: 0x00C74930
    virtual unsigned int GetTypeHash() const { return uEXPRESSION_TYPE_LENGTH; }
    // match: 0x00C74970
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const { xStream << uCHUNK_VERSION; }
    // match: 0x00C749D0
    virtual bool ReadFromChunkStream(Asura_Chunk_Stream &xStream) { unsigned int uVersion; xStream >> uVersion; ASURA_ASSERT(uVersion == uCHUNK_VERSION, "Chunk error"); return true; }
    static const unsigned int uCHUNK_VERSION = 0u;
    virtual bool Evaluate(Asura_Any_Type &xResult, const Asura_Any_Expression::Context &xContext) const;

    // match: 0x00C74AC0
    virtual unsigned int GetNumOperands() const { return 1; }
    // match: 0x00C74B00
    virtual bool IsFunction() const { return true; }
    virtual void GetRenderText(char *szRenderText, unsigned int uBufferSize, const Asura_Any_Expression::Context &xContext) const;
};














// vtable: 0x0193082C
class Asura_Any_Expression_Distance : public Asura_Any_Expression_Node {
public:
    // match: 0x00C746C0
    virtual unsigned int GetTypeHash() const { return uEXPRESSION_TYPE_DISTANCE; }
    // match: 0x00C74700
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const { xStream << uCHUNK_VERSION; }
    // match: 0x00C74760
    virtual bool ReadFromChunkStream(Asura_Chunk_Stream &xStream) { unsigned int uVersion; xStream >> uVersion; ASURA_ASSERT(uVersion == uCHUNK_VERSION, "Chunk error"); return true; }
    static const unsigned int uCHUNK_VERSION = 0u;
    virtual bool Evaluate(Asura_Any_Type &xResult, const Asura_Any_Expression::Context &xContext) const;

    // match: 0x00C74850
    virtual unsigned int GetNumOperands() const { return 2; }
    // match: 0x00C74890
    virtual bool IsFunction() const { return true; }
    virtual void GetRenderText(char *szRenderText, unsigned int uBufferSize, const Asura_Any_Expression::Context &xContext) const;
};














// vtable: 0x01930800
class Asura_Any_Expression_Angle : public Asura_Any_Expression_Node {
public:
    // match: 0x00C74450
    virtual unsigned int GetTypeHash() const { return uEXPRESSION_TYPE_ANGLE; }
    // match: 0x00C74490
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const { xStream << uCHUNK_VERSION; }
    // match: 0x00C744F0
    virtual bool ReadFromChunkStream(Asura_Chunk_Stream &xStream) { unsigned int uVersion; xStream >> uVersion; ASURA_ASSERT(uVersion == uCHUNK_VERSION, "Chunk error"); return true; }
    static const unsigned int uCHUNK_VERSION = 0u;
    virtual bool Evaluate(Asura_Any_Type &xResult, const Asura_Any_Expression::Context &xContext) const;

    // match: 0x00C745E0
    virtual unsigned int GetNumOperands() const { return 2; }
    // match: 0x00C74620
    virtual bool IsFunction() const { return true; }
    virtual void GetRenderText(char *szRenderText, unsigned int uBufferSize, const Asura_Any_Expression::Context &xContext) const;
};














// vtable: 0x019308B0
class Asura_Any_Expression_NOT : public Asura_Any_Expression_Node {
public:
    // match: 0x00C74E10
    virtual unsigned int GetTypeHash() const { return uEXPRESSION_TYPE_NOT; }
    // match: 0x00C74E50
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const { xStream << uCHUNK_VERSION; }
    // match: 0x00C74EB0
    virtual bool ReadFromChunkStream(Asura_Chunk_Stream &xStream) { unsigned int uVersion; xStream >> uVersion; ASURA_ASSERT(uVersion == uCHUNK_VERSION, "Chunk error"); return true; }
    static const unsigned int uCHUNK_VERSION = 0u;
    virtual bool Evaluate(Asura_Any_Type &xResult, const Asura_Any_Expression::Context &xContext) const;

    // match: 0x00C74FA0
    virtual unsigned int GetNumOperands() const { return 1; }
    // match: 0x00C74FE0
    virtual bool IsFunction() const { return true; }
    virtual void GetRenderText(char *szRenderText, unsigned int uBufferSize, const Asura_Any_Expression::Context &xContext) const;
};














// vtable: 0x019308DC
class Asura_Any_Expression_Random : public Asura_Any_Expression_Node {
public:
    // match: 0x00C75080
    virtual unsigned int GetTypeHash() const { return uEXPRESSION_TYPE_RANDOM; }
    // match: 0x00C750C0
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const { xStream << uCHUNK_VERSION; }
    // match: 0x00C75120
    virtual bool ReadFromChunkStream(Asura_Chunk_Stream &xStream) { unsigned int uVersion; xStream >> uVersion; ASURA_ASSERT(uVersion == uCHUNK_VERSION, "Chunk error"); return true; }
    static const unsigned int uCHUNK_VERSION = 0u;
    virtual bool Evaluate(Asura_Any_Type &xResult, const Asura_Any_Expression::Context &xContext) const;

    // match: 0x00C75210
    virtual unsigned int GetNumOperands() const { return 2; }
    // match: 0x00C75250
    virtual bool IsFunction() const { return true; }
    virtual void GetRenderText(char *szRenderText, unsigned int uBufferSize, const Asura_Any_Expression::Context &xContext) const;
};














// vtable: 0x01930908
class Asura_Any_Expression_Ternary : public Asura_Any_Expression_Node {
public:
    // match: 0x00C752F0
    virtual unsigned int GetTypeHash() const { return uEXPRESSION_TYPE_TERNARY; }
    // match: 0x00C75330
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const { xStream << uCHUNK_VERSION; }
    // match: 0x00C75390
    virtual bool ReadFromChunkStream(Asura_Chunk_Stream &xStream) { unsigned int uVersion; xStream >> uVersion; ASURA_ASSERT(uVersion == uCHUNK_VERSION, "Chunk error"); return true; }
    static const unsigned int uCHUNK_VERSION = 0u;
    virtual bool Evaluate(Asura_Any_Type &xResult, const Asura_Any_Expression::Context &xContext) const;

    // match: 0x00C75480
    virtual unsigned int GetNumOperands() const { return 3; }
    // match: 0x00C754C0
    virtual bool IsFunction() const { return true; }
    virtual void GetRenderText(char *szRenderText, unsigned int uBufferSize, const Asura_Any_Expression::Context &xContext) const;
};















// vtable: 0x01930934
class Asura_Any_Expression_Vector : public Asura_Any_Expression_Node {
public:
    // match: 0x00C75560
    virtual unsigned int GetTypeHash() const { return uEXPRESSION_TYPE_VECTOR; }
    // match: 0x00C755A0
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const { xStream << uCHUNK_VERSION; }
    // match: 0x00C75600
    virtual bool ReadFromChunkStream(Asura_Chunk_Stream &xStream) { unsigned int uVersion; xStream >> uVersion; ASURA_ASSERT(uVersion == uCHUNK_VERSION, "Chunk error"); return true; }
    static const unsigned int uCHUNK_VERSION = 0u;
    virtual bool Evaluate(Asura_Any_Type &xResult, const Asura_Any_Expression::Context &xContext) const;

    // match: 0x00C756F0
    virtual unsigned int GetNumOperands() const { return 3; }
    // match: 0x00C75730
    virtual bool IsFunction() const { return true; }
    virtual void GetRenderText(char *szRenderText, unsigned int uBufferSize, const Asura_Any_Expression::Context &xContext) const;
};














// vtable: 0x01930884
class Asura_Any_Expression_Normalise : public Asura_Any_Expression_Node {
public:
    // match: 0x00C74BA0
    virtual unsigned int GetTypeHash() const { return uEXPRESSION_TYPE_NORMALISE; }
    // match: 0x00C74BE0
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const { xStream << uCHUNK_VERSION; }
    // match: 0x00C74C40
    virtual bool ReadFromChunkStream(Asura_Chunk_Stream &xStream) { unsigned int uVersion; xStream >> uVersion; ASURA_ASSERT(uVersion == uCHUNK_VERSION, "Chunk error"); return true; }
    static const unsigned int uCHUNK_VERSION = 0u;
    virtual bool Evaluate(Asura_Any_Type &xResult, const Asura_Any_Expression::Context &xContext) const;

    // match: 0x00C74D30
    virtual unsigned int GetNumOperands() const { return 1; }
    // match: 0x00C74D70
    virtual bool IsFunction() const { return true; }
    virtual void GetRenderText(char *szRenderText, unsigned int uBufferSize, const Asura_Any_Expression::Context &xContext) const;
};














// vtable: 0x01930960
class Asura_Any_Expression_Add : public Asura_Any_Expression_Node {
public:
    // match: 0x00C757D0
    virtual unsigned int GetTypeHash() const { return uEXPRESSION_TYPE_ADD; }
    // match: 0x00C75810
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const { xStream << uCHUNK_VERSION; }
    // match: 0x00C75870
    virtual bool ReadFromChunkStream(Asura_Chunk_Stream &xStream) { unsigned int uVersion; xStream >> uVersion; ASURA_ASSERT(uVersion == uCHUNK_VERSION, "Chunk error"); return true; }
    static const unsigned int uCHUNK_VERSION = 0u;
    virtual bool Evaluate(Asura_Any_Type &xResult, const Asura_Any_Expression::Context &xContext) const;

    // match: 0x00C75960
    virtual unsigned int GetNumOperands() const { return 2; }
    // match: 0x00C759A0
    virtual bool IsFunction() const { return false; }
    virtual void GetRenderText(char *szRenderText, unsigned int uBufferSize, const Asura_Any_Expression::Context &xContext) const;
};














// vtable: 0x01930A3C
class Asura_Any_Expression_Subtract : public Asura_Any_Expression_Node {
public:
    // match: 0x00C76400
    virtual unsigned int GetTypeHash() const { return uEXPRESSION_TYPE_SUBTRACT; }
    // match: 0x00C76440
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const { xStream << uCHUNK_VERSION; }
    // match: 0x00C764A0
    virtual bool ReadFromChunkStream(Asura_Chunk_Stream &xStream) { unsigned int uVersion; xStream >> uVersion; ASURA_ASSERT(uVersion == uCHUNK_VERSION, "Chunk error"); return true; }
    static const unsigned int uCHUNK_VERSION = 0u;
    virtual bool Evaluate(Asura_Any_Type &xResult, const Asura_Any_Expression::Context &xContext) const;

    // match: 0x00C76590
    virtual unsigned int GetNumOperands() const { return 2; }
    // match: 0x00C765D0
    virtual bool IsFunction() const { return false; }
    virtual void GetRenderText(char *szRenderText, unsigned int uBufferSize, const Asura_Any_Expression::Context &xContext) const;
};














// vtable: 0x019309E4
class Asura_Any_Expression_Multiply : public Asura_Any_Expression_Node {
public:
    // match: 0x00C75F20
    virtual unsigned int GetTypeHash() const { return uEXPRESSION_TYPE_MULTIPLY; }
    // match: 0x00C75F60
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const { xStream << uCHUNK_VERSION; }
    // match: 0x00C75FC0
    virtual bool ReadFromChunkStream(Asura_Chunk_Stream &xStream) { unsigned int uVersion; xStream >> uVersion; ASURA_ASSERT(uVersion == uCHUNK_VERSION, "Chunk error"); return true; }
    static const unsigned int uCHUNK_VERSION = 0u;
    virtual bool Evaluate(Asura_Any_Type &xResult, const Asura_Any_Expression::Context &xContext) const;

    // match: 0x00C760B0
    virtual unsigned int GetNumOperands() const { return 2; }
    // match: 0x00C760F0
    virtual bool IsFunction() const { return false; }
    virtual void GetRenderText(char *szRenderText, unsigned int uBufferSize, const Asura_Any_Expression::Context &xContext) const;
};














// vtable: 0x019309B8
class Asura_Any_Expression_Divide : public Asura_Any_Expression_Node {
public:
    // match: 0x00C75CB0
    virtual unsigned int GetTypeHash() const { return uEXPRESSION_TYPE_DIVIDE; }
    // match: 0x00C75CF0
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const { xStream << uCHUNK_VERSION; }
    // match: 0x00C75D50
    virtual bool ReadFromChunkStream(Asura_Chunk_Stream &xStream) { unsigned int uVersion; xStream >> uVersion; ASURA_ASSERT(uVersion == uCHUNK_VERSION, "Chunk error"); return true; }
    static const unsigned int uCHUNK_VERSION = 0u;
    virtual bool Evaluate(Asura_Any_Type &xResult, const Asura_Any_Expression::Context &xContext) const;

    // match: 0x00C75E40
    virtual unsigned int GetNumOperands() const { return 2; }
    // match: 0x00C75E80
    virtual bool IsFunction() const { return false; }
    virtual void GetRenderText(char *szRenderText, unsigned int uBufferSize, const Asura_Any_Expression::Context &xContext) const;
};














// vtable: 0x0193098C
class Asura_Any_Expression_AND : public Asura_Any_Expression_Node {
public:
    // match: 0x00C75A40
    virtual unsigned int GetTypeHash() const { return uEXPRESSION_TYPE_AND; }
    // match: 0x00C75A80
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const { xStream << uCHUNK_VERSION; }
    // match: 0x00C75AE0
    virtual bool ReadFromChunkStream(Asura_Chunk_Stream &xStream) { unsigned int uVersion; xStream >> uVersion; ASURA_ASSERT(uVersion == uCHUNK_VERSION, "Chunk error"); return true; }
    static const unsigned int uCHUNK_VERSION = 0u;
    virtual bool Evaluate(Asura_Any_Type &xResult, const Asura_Any_Expression::Context &xContext) const;

    // match: 0x00C75BD0
    virtual unsigned int GetNumOperands() const { return 2; }
    // match: 0x00C75C10
    virtual bool IsFunction() const { return false; }
    virtual void GetRenderText(char *szRenderText, unsigned int uBufferSize, const Asura_Any_Expression::Context &xContext) const;
};














// vtable: 0x01930A10
class Asura_Any_Expression_OR : public Asura_Any_Expression_Node {
public:
    // match: 0x00C76190
    virtual unsigned int GetTypeHash() const { return uEXPRESSION_TYPE_OR; }
    // match: 0x00C761D0
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const { xStream << uCHUNK_VERSION; }
    // match: 0x00C76230
    virtual bool ReadFromChunkStream(Asura_Chunk_Stream &xStream) { unsigned int uVersion; xStream >> uVersion; ASURA_ASSERT(uVersion == uCHUNK_VERSION, "Chunk error"); return true; }
    static const unsigned int uCHUNK_VERSION = 0u;
    virtual bool Evaluate(Asura_Any_Type &xResult, const Asura_Any_Expression::Context &xContext) const;

    // match: 0x00C76320
    virtual unsigned int GetNumOperands() const { return 2; }
    // match: 0x00C76360
    virtual bool IsFunction() const { return false; }
    virtual void GetRenderText(char *szRenderText, unsigned int uBufferSize, const Asura_Any_Expression::Context &xContext) const;
};














// vtable: 0x01930A68
class Asura_Any_Expression_Equivalence : public Asura_Any_Expression_Node {
public:
    // match: 0x00C76670
    virtual unsigned int GetTypeHash() const { return uEXPRESSION_TYPE_EQUIVALENCE; }
    // match: 0x00C766B0
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const { xStream << uCHUNK_VERSION; }
    // match: 0x00C76710
    virtual bool ReadFromChunkStream(Asura_Chunk_Stream &xStream) { unsigned int uVersion; xStream >> uVersion; ASURA_ASSERT(uVersion == uCHUNK_VERSION, "Chunk error"); return true; }
    static const unsigned int uCHUNK_VERSION = 0u;
    virtual bool Evaluate(Asura_Any_Type &xResult, const Asura_Any_Expression::Context &xContext) const;

    // match: 0x00C76800
    virtual unsigned int GetNumOperands() const { return 2; }
    // match: 0x00C76840
    virtual bool IsFunction() const { return false; }
    virtual void GetRenderText(char *szRenderText, unsigned int uBufferSize, const Asura_Any_Expression::Context &xContext) const;
};














// vtable: 0x01930AEC
class Asura_Any_Expression_Inequivalence : public Asura_Any_Expression_Node {
public:
    // match: 0x00C76DC0
    virtual unsigned int GetTypeHash() const { return uEXPRESSION_TYPE_INEQUIVALENCE; }
    // match: 0x00C76E00
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const { xStream << uCHUNK_VERSION; }
    // match: 0x00C76E60
    virtual bool ReadFromChunkStream(Asura_Chunk_Stream &xStream) { unsigned int uVersion; xStream >> uVersion; ASURA_ASSERT(uVersion == uCHUNK_VERSION, "Chunk error"); return true; }
    static const unsigned int uCHUNK_VERSION = 0u;
    virtual bool Evaluate(Asura_Any_Type &xResult, const Asura_Any_Expression::Context &xContext) const;

    // match: 0x00C76F50
    virtual unsigned int GetNumOperands() const { return 2; }
    // match: 0x00C76F90
    virtual bool IsFunction() const { return false; }
    virtual void GetRenderText(char *szRenderText, unsigned int uBufferSize, const Asura_Any_Expression::Context &xContext) const;
};














// vtable: 0x01930A94
class Asura_Any_Expression_GreaterThan : public Asura_Any_Expression_Node {
public:
    // match: 0x00C768E0
    virtual unsigned int GetTypeHash() const { return uEXPRESSION_TYPE_GREATERTHAN; }
    // match: 0x00C76920
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const { xStream << uCHUNK_VERSION; }
    // match: 0x00C76980
    virtual bool ReadFromChunkStream(Asura_Chunk_Stream &xStream) { unsigned int uVersion; xStream >> uVersion; ASURA_ASSERT(uVersion == uCHUNK_VERSION, "Chunk error"); return true; }
    static const unsigned int uCHUNK_VERSION = 0u;
    virtual bool Evaluate(Asura_Any_Type &xResult, const Asura_Any_Expression::Context &xContext) const;

    // match: 0x00C76A70
    virtual unsigned int GetNumOperands() const { return 2; }
    // match: 0x00C76AB0
    virtual bool IsFunction() const { return false; }
    virtual void GetRenderText(char *szRenderText, unsigned int uBufferSize, const Asura_Any_Expression::Context &xContext) const;
};














// vtable: 0x01930AC0
class Asura_Any_Expression_GreaterThanEquals : public Asura_Any_Expression_Node {
public:
    // match: 0x00C76B50
    virtual unsigned int GetTypeHash() const { return uEXPRESSION_TYPE_GREATERTHANEQUALS; }
    // match: 0x00C76B90
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const { xStream << uCHUNK_VERSION; }
    // match: 0x00C76BF0
    virtual bool ReadFromChunkStream(Asura_Chunk_Stream &xStream) { unsigned int uVersion; xStream >> uVersion; ASURA_ASSERT(uVersion == uCHUNK_VERSION, "Chunk error"); return true; }
    static const unsigned int uCHUNK_VERSION = 0u;
    virtual bool Evaluate(Asura_Any_Type &xResult, const Asura_Any_Expression::Context &xContext) const;

    // match: 0x00C76CE0
    virtual unsigned int GetNumOperands() const { return 2; }
    // match: 0x00C76D20
    virtual bool IsFunction() const { return false; }
    virtual void GetRenderText(char *szRenderText, unsigned int uBufferSize, const Asura_Any_Expression::Context &xContext) const;
};














// vtable: 0x01930B18
class Asura_Any_Expression_LessThan : public Asura_Any_Expression_Node {
public:
    // match: 0x00C77030
    virtual unsigned int GetTypeHash() const { return uEXPRESSION_TYPE_LESSTHAN; }
    // match: 0x00C77070
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const { xStream << uCHUNK_VERSION; }
    // match: 0x00C770D0
    virtual bool ReadFromChunkStream(Asura_Chunk_Stream &xStream) { unsigned int uVersion; xStream >> uVersion; ASURA_ASSERT(uVersion == uCHUNK_VERSION, "Chunk error"); return true; }
    static const unsigned int uCHUNK_VERSION = 0u;
    virtual bool Evaluate(Asura_Any_Type &xResult, const Asura_Any_Expression::Context &xContext) const;

    // match: 0x00C771C0
    virtual unsigned int GetNumOperands() const { return 2; }
    // match: 0x00C77200
    virtual bool IsFunction() const { return false; }
    virtual void GetRenderText(char *szRenderText, unsigned int uBufferSize, const Asura_Any_Expression::Context &xContext) const;
};














// vtable: 0x01930B44
class Asura_Any_Expression_LessThanEquals : public Asura_Any_Expression_Node {
public:
    // match: 0x00C772A0
    virtual unsigned int GetTypeHash() const { return uEXPRESSION_TYPE_LESSTHANEQUALS; }
    // match: 0x00C772E0
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const { xStream << uCHUNK_VERSION; }
    // match: 0x00C77340
    virtual bool ReadFromChunkStream(Asura_Chunk_Stream &xStream) { unsigned int uVersion; xStream >> uVersion; ASURA_ASSERT(uVersion == uCHUNK_VERSION, "Chunk error"); return true; }
    static const unsigned int uCHUNK_VERSION = 0u;
    virtual bool Evaluate(Asura_Any_Type &xResult, const Asura_Any_Expression::Context &xContext) const;

    // match: 0x00C77430
    virtual unsigned int GetNumOperands() const { return 2; }
    // match: 0x00C77470
    virtual bool IsFunction() const { return false; }
    virtual void GetRenderText(char *szRenderText, unsigned int uBufferSize, const Asura_Any_Expression::Context &xContext) const;
};
















// vtable: 0x01930F70
class Asura_Any_Expression_Blank : public Asura_Any_Expression_Node {
public:
    // match: 0x00C7F4B0
    virtual unsigned int GetTypeHash() const { return uEXPRESSION_TYPE_BLANK; }
    // match: 0x00C7F4F0
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const { xStream << uCHUNK_VERSION; }
    // match: 0x00C7F550
    virtual bool ReadFromChunkStream(Asura_Chunk_Stream &xStream) { unsigned int uVersion; xStream >> uVersion; ASURA_ASSERT(uVersion == uCHUNK_VERSION, "Chunk error"); return true; }
    static const unsigned int uCHUNK_VERSION = 0u;
    Asura_Any_Expression_Blank();
    virtual bool Evaluate(Asura_Any_Type &xResult, const Asura_Any_Expression::Context &xContext) const;



    // match: 0x00C7F640
    virtual bool IsFunction() const { return false; }
    // match: 0x00C7F680
    virtual bool IsValid(const Asura_Any_Expression::Context &xContext) const { return false; }
    virtual void GetRenderText(char *szRenderText, unsigned int uBufferSize, const Asura_Any_Expression::Context &xContext) const;
};
















// vtable: 0x01930B70
class Asura_Any_Expression_Assign : public Asura_Any_Expression_Node {
public:
    // match: 0x00C77510
    virtual unsigned int GetTypeHash() const { return uEXPRESSION_TYPE_ASSIGN; }
    // match: 0x00C77550
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const { xStream << uCHUNK_VERSION; }
    // match: 0x00C775B0
    virtual bool ReadFromChunkStream(Asura_Chunk_Stream &xStream) { unsigned int uVersion; xStream >> uVersion; ASURA_ASSERT(uVersion == uCHUNK_VERSION, "Chunk error"); return true; }
    static const unsigned int uCHUNK_VERSION = 0u;
    virtual bool Evaluate(Asura_Any_Type &xResult, const Asura_Any_Expression::Context &xContext) const;

    // match: 0x00C776A0
    virtual unsigned int GetNumOperands() const { return 2; }
    // match: 0x00C776E0
    virtual bool IsFunction() const { return false; }
    virtual void GetRenderText(char *szRenderText, unsigned int uBufferSize, const Asura_Any_Expression::Context &xContext) const;
};









// vtable: 0x01930FA0
class Asura_Any_Expression_Property : public Asura_Any_Expression_Node {
public:
    enum PropertySource {
        BBD_VAR = 0,
        ENTITY_INSTANCE = 1,
        OWNER = 2,
        GAME_SERVER = 3,
        PLAYER = 4,
        NUM_PROPERTY_SOURCES = 5,
    };

    // match: 0x00C7F900
    virtual unsigned int GetTypeHash() const { return uEXPRESSION_TYPE_PROPERTY; }
    Asura_Any_Expression_Property();
    virtual bool Evaluate(Asura_Any_Type &xResult, const Asura_Any_Expression::Context &xContext) const;
    bool SetPropertyValue(const Asura_Any_Type &xValue, const Asura_Any_Expression::Context &xContext) const;





    // match: 0x00C7F940
    virtual unsigned int GetNumOperands() const { return 0; }
    // match: 0x00C7F980
    virtual bool IsFunction() const { return false; }
    virtual bool IsValid(const Asura_Any_Expression::Context &xContext) const;
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    virtual bool ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void GetRenderText(char *szRenderText, unsigned int uBufferSize, const Asura_Any_Expression::Context &xContext) const;
private:
    bool GetProperty(const unsigned int uPropertyIndex, Asura_Any_Type &xValue, const Asura_Any_Type &xAdditionalData) const;
    bool SetPropertyValueFromSpecialGuid(const unsigned int uGuid, const Asura_Any_Type &xValue, const Asura_Any_Expression::Context &xContext) const;
    bool SetProperty(const unsigned int uPropertyIndex, const Asura_GuidAndUserData &xGAndUD, const Asura_Any_Type &xValue, const Asura_Any_Type &xAdditionalData) const;
    static const unsigned int uCURRENT_CHUNK_VERSION = 2u;
    /* 0x0010 */ unsigned int m_uPropertySource;
    /* 0x0014 */ unsigned int m_uInstanceGuid;
    /* 0x0018 */ Asura_Blackboard_Var_Ref m_xBBDVarRef;
    static const unsigned int uMAX_PROPERTIES = 3u;
    /* 0x0020 */ unsigned int m_auPropertyHashID[uMAX_PROPERTIES];
    /* 0x002C */ Asura_Any_Types::Type m_aePropertyType[uMAX_PROPERTIES];
};








































































































































































































// vtable: 0x01930FDC
class Asura_Any_Expression_BPParam : public Asura_Any_Expression_Node {
public:
    // match: 0x00C80FB0
    virtual unsigned int GetTypeHash() const { return uEXPRESSION_TYPE_BPPARAM; }
    Asura_Any_Expression_BPParam();
    virtual bool Evaluate(Asura_Any_Type &xResult, const Asura_Any_Expression::Context &xContext) const;




    // match: 0x00C80FF0
    virtual unsigned int GetNumOperands() const { return 0; }
    // match: 0x00C81030
    virtual bool IsFunction() const { return false; }
    virtual bool IsValid(const Asura_Any_Expression::Context &xContext) const;
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    virtual bool ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void GetRenderText(char *szRenderText, unsigned int uBufferSize, const Asura_Any_Expression::Context &xContext) const;
private:
    static const unsigned int uCHUNK_VERSION = 0u;
    /* 0x0010 */ Asura_Blueprint_Param_Reference m_xBPParamRef;
};
