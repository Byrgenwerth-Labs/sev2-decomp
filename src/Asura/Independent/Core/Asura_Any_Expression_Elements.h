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

































// pdbx: 0x21C09, 16 bytes, vtable 0x01930744
class Asura_Any_Expression_Abs : public Asura_Any_Expression_Node {
public:
    virtual unsigned int GetTypeHash() const;
    static const unsigned int uCHUNK_VERSION;
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    virtual bool ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual bool Evaluate(Asura_Any_Type &xResult, const Asura_Any_Expression::Context &xContext) const;
    virtual unsigned int GetNumOperands() const;
    virtual bool IsFunction() const;
    virtual void GetRenderText(char *szRenderText, unsigned int uBufferSize, const Asura_Any_Expression::Context &xContext) const;
};




















// pdbx: 0x21C1E, 16 bytes, vtable 0x01930858
class Asura_Any_Expression_Length : public Asura_Any_Expression_Node {
public:
    virtual unsigned int GetTypeHash() const;
    static const unsigned int uCHUNK_VERSION;
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    virtual bool ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual bool Evaluate(Asura_Any_Type &xResult, const Asura_Any_Expression::Context &xContext) const;
    virtual unsigned int GetNumOperands() const;
    virtual bool IsFunction() const;
    virtual void GetRenderText(char *szRenderText, unsigned int uBufferSize, const Asura_Any_Expression::Context &xContext) const;
};




















// pdbx: 0x21C33, 16 bytes, vtable 0x0193082C
class Asura_Any_Expression_Distance : public Asura_Any_Expression_Node {
public:
    virtual unsigned int GetTypeHash() const;
    static const unsigned int uCHUNK_VERSION;
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    virtual bool ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual bool Evaluate(Asura_Any_Type &xResult, const Asura_Any_Expression::Context &xContext) const;
    virtual unsigned int GetNumOperands() const;
    virtual bool IsFunction() const;
    virtual void GetRenderText(char *szRenderText, unsigned int uBufferSize, const Asura_Any_Expression::Context &xContext) const;
};




















// pdbx: 0x21C48, 16 bytes, vtable 0x01930800
class Asura_Any_Expression_Angle : public Asura_Any_Expression_Node {
public:
    virtual unsigned int GetTypeHash() const;
    static const unsigned int uCHUNK_VERSION;
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    virtual bool ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual bool Evaluate(Asura_Any_Type &xResult, const Asura_Any_Expression::Context &xContext) const;
    virtual unsigned int GetNumOperands() const;
    virtual bool IsFunction() const;
    virtual void GetRenderText(char *szRenderText, unsigned int uBufferSize, const Asura_Any_Expression::Context &xContext) const;
};




















// pdbx: 0x21C5D, 16 bytes, vtable 0x019308B0
class Asura_Any_Expression_NOT : public Asura_Any_Expression_Node {
public:
    virtual unsigned int GetTypeHash() const;
    static const unsigned int uCHUNK_VERSION;
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    virtual bool ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual bool Evaluate(Asura_Any_Type &xResult, const Asura_Any_Expression::Context &xContext) const;
    virtual unsigned int GetNumOperands() const;
    virtual bool IsFunction() const;
    virtual void GetRenderText(char *szRenderText, unsigned int uBufferSize, const Asura_Any_Expression::Context &xContext) const;
};




















// pdbx: 0x21C72, 16 bytes, vtable 0x019308DC
class Asura_Any_Expression_Random : public Asura_Any_Expression_Node {
public:
    virtual unsigned int GetTypeHash() const;
    static const unsigned int uCHUNK_VERSION;
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    virtual bool ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual bool Evaluate(Asura_Any_Type &xResult, const Asura_Any_Expression::Context &xContext) const;
    virtual unsigned int GetNumOperands() const;
    virtual bool IsFunction() const;
    virtual void GetRenderText(char *szRenderText, unsigned int uBufferSize, const Asura_Any_Expression::Context &xContext) const;
};




















// pdbx: 0x21C87, 16 bytes, vtable 0x01930908
class Asura_Any_Expression_Ternary : public Asura_Any_Expression_Node {
public:
    virtual unsigned int GetTypeHash() const;
    static const unsigned int uCHUNK_VERSION;
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    virtual bool ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual bool Evaluate(Asura_Any_Type &xResult, const Asura_Any_Expression::Context &xContext) const;
    virtual unsigned int GetNumOperands() const;
    virtual bool IsFunction() const;
    virtual void GetRenderText(char *szRenderText, unsigned int uBufferSize, const Asura_Any_Expression::Context &xContext) const;
};





















// pdbx: 0x21C9C, 16 bytes, vtable 0x01930934
class Asura_Any_Expression_Vector : public Asura_Any_Expression_Node {
public:
    virtual unsigned int GetTypeHash() const;
    static const unsigned int uCHUNK_VERSION;
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    virtual bool ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual bool Evaluate(Asura_Any_Type &xResult, const Asura_Any_Expression::Context &xContext) const;
    virtual unsigned int GetNumOperands() const;
    virtual bool IsFunction() const;
    virtual void GetRenderText(char *szRenderText, unsigned int uBufferSize, const Asura_Any_Expression::Context &xContext) const;
};




















// pdbx: 0x21CB1, 16 bytes, vtable 0x01930884
class Asura_Any_Expression_Normalise : public Asura_Any_Expression_Node {
public:
    virtual unsigned int GetTypeHash() const;
    static const unsigned int uCHUNK_VERSION;
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    virtual bool ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual bool Evaluate(Asura_Any_Type &xResult, const Asura_Any_Expression::Context &xContext) const;
    virtual unsigned int GetNumOperands() const;
    virtual bool IsFunction() const;
    virtual void GetRenderText(char *szRenderText, unsigned int uBufferSize, const Asura_Any_Expression::Context &xContext) const;
};




















// pdbx: 0x21CC6, 16 bytes, vtable 0x01930960
class Asura_Any_Expression_Add : public Asura_Any_Expression_Node {
public:
    virtual unsigned int GetTypeHash() const;
    static const unsigned int uCHUNK_VERSION;
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    virtual bool ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual bool Evaluate(Asura_Any_Type &xResult, const Asura_Any_Expression::Context &xContext) const;
    virtual unsigned int GetNumOperands() const;
    virtual bool IsFunction() const;
    virtual void GetRenderText(char *szRenderText, unsigned int uBufferSize, const Asura_Any_Expression::Context &xContext) const;
};




















// pdbx: 0x21CDB, 16 bytes, vtable 0x01930A3C
class Asura_Any_Expression_Subtract : public Asura_Any_Expression_Node {
public:
    virtual unsigned int GetTypeHash() const;
    static const unsigned int uCHUNK_VERSION;
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    virtual bool ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual bool Evaluate(Asura_Any_Type &xResult, const Asura_Any_Expression::Context &xContext) const;
    virtual unsigned int GetNumOperands() const;
    virtual bool IsFunction() const;
    virtual void GetRenderText(char *szRenderText, unsigned int uBufferSize, const Asura_Any_Expression::Context &xContext) const;
};




















// pdbx: 0x21CF0, 16 bytes, vtable 0x019309E4
class Asura_Any_Expression_Multiply : public Asura_Any_Expression_Node {
public:
    virtual unsigned int GetTypeHash() const;
    static const unsigned int uCHUNK_VERSION;
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    virtual bool ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual bool Evaluate(Asura_Any_Type &xResult, const Asura_Any_Expression::Context &xContext) const;
    virtual unsigned int GetNumOperands() const;
    virtual bool IsFunction() const;
    virtual void GetRenderText(char *szRenderText, unsigned int uBufferSize, const Asura_Any_Expression::Context &xContext) const;
};




















// pdbx: 0x21D05, 16 bytes, vtable 0x019309B8
class Asura_Any_Expression_Divide : public Asura_Any_Expression_Node {
public:
    virtual unsigned int GetTypeHash() const;
    static const unsigned int uCHUNK_VERSION;
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    virtual bool ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual bool Evaluate(Asura_Any_Type &xResult, const Asura_Any_Expression::Context &xContext) const;
    virtual unsigned int GetNumOperands() const;
    virtual bool IsFunction() const;
    virtual void GetRenderText(char *szRenderText, unsigned int uBufferSize, const Asura_Any_Expression::Context &xContext) const;
};




















// pdbx: 0x21D1A, 16 bytes, vtable 0x0193098C
class Asura_Any_Expression_AND : public Asura_Any_Expression_Node {
public:
    virtual unsigned int GetTypeHash() const;
    static const unsigned int uCHUNK_VERSION;
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    virtual bool ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual bool Evaluate(Asura_Any_Type &xResult, const Asura_Any_Expression::Context &xContext) const;
    virtual unsigned int GetNumOperands() const;
    virtual bool IsFunction() const;
    virtual void GetRenderText(char *szRenderText, unsigned int uBufferSize, const Asura_Any_Expression::Context &xContext) const;
};




















// pdbx: 0x21D2F, 16 bytes, vtable 0x01930A10
class Asura_Any_Expression_OR : public Asura_Any_Expression_Node {
public:
    virtual unsigned int GetTypeHash() const;
    static const unsigned int uCHUNK_VERSION;
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    virtual bool ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual bool Evaluate(Asura_Any_Type &xResult, const Asura_Any_Expression::Context &xContext) const;
    virtual unsigned int GetNumOperands() const;
    virtual bool IsFunction() const;
    virtual void GetRenderText(char *szRenderText, unsigned int uBufferSize, const Asura_Any_Expression::Context &xContext) const;
};




















// pdbx: 0x21D44, 16 bytes, vtable 0x01930A68
class Asura_Any_Expression_Equivalence : public Asura_Any_Expression_Node {
public:
    virtual unsigned int GetTypeHash() const;
    static const unsigned int uCHUNK_VERSION;
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    virtual bool ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual bool Evaluate(Asura_Any_Type &xResult, const Asura_Any_Expression::Context &xContext) const;
    virtual unsigned int GetNumOperands() const;
    virtual bool IsFunction() const;
    virtual void GetRenderText(char *szRenderText, unsigned int uBufferSize, const Asura_Any_Expression::Context &xContext) const;
};




















// pdbx: 0x21D59, 16 bytes, vtable 0x01930AEC
class Asura_Any_Expression_Inequivalence : public Asura_Any_Expression_Node {
public:
    virtual unsigned int GetTypeHash() const;
    static const unsigned int uCHUNK_VERSION;
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    virtual bool ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual bool Evaluate(Asura_Any_Type &xResult, const Asura_Any_Expression::Context &xContext) const;
    virtual unsigned int GetNumOperands() const;
    virtual bool IsFunction() const;
    virtual void GetRenderText(char *szRenderText, unsigned int uBufferSize, const Asura_Any_Expression::Context &xContext) const;
};




















// pdbx: 0x21D6E, 16 bytes, vtable 0x01930A94
class Asura_Any_Expression_GreaterThan : public Asura_Any_Expression_Node {
public:
    virtual unsigned int GetTypeHash() const;
    static const unsigned int uCHUNK_VERSION;
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    virtual bool ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual bool Evaluate(Asura_Any_Type &xResult, const Asura_Any_Expression::Context &xContext) const;
    virtual unsigned int GetNumOperands() const;
    virtual bool IsFunction() const;
    virtual void GetRenderText(char *szRenderText, unsigned int uBufferSize, const Asura_Any_Expression::Context &xContext) const;
};




















// pdbx: 0x21D83, 16 bytes, vtable 0x01930AC0
class Asura_Any_Expression_GreaterThanEquals : public Asura_Any_Expression_Node {
public:
    virtual unsigned int GetTypeHash() const;
    static const unsigned int uCHUNK_VERSION;
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    virtual bool ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual bool Evaluate(Asura_Any_Type &xResult, const Asura_Any_Expression::Context &xContext) const;
    virtual unsigned int GetNumOperands() const;
    virtual bool IsFunction() const;
    virtual void GetRenderText(char *szRenderText, unsigned int uBufferSize, const Asura_Any_Expression::Context &xContext) const;
};




















// pdbx: 0x21D98, 16 bytes, vtable 0x01930B18
class Asura_Any_Expression_LessThan : public Asura_Any_Expression_Node {
public:
    virtual unsigned int GetTypeHash() const;
    static const unsigned int uCHUNK_VERSION;
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    virtual bool ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual bool Evaluate(Asura_Any_Type &xResult, const Asura_Any_Expression::Context &xContext) const;
    virtual unsigned int GetNumOperands() const;
    virtual bool IsFunction() const;
    virtual void GetRenderText(char *szRenderText, unsigned int uBufferSize, const Asura_Any_Expression::Context &xContext) const;
};




















// pdbx: 0x21DAD, 16 bytes, vtable 0x01930B44
class Asura_Any_Expression_LessThanEquals : public Asura_Any_Expression_Node {
public:
    virtual unsigned int GetTypeHash() const;
    static const unsigned int uCHUNK_VERSION;
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    virtual bool ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual bool Evaluate(Asura_Any_Type &xResult, const Asura_Any_Expression::Context &xContext) const;
    virtual unsigned int GetNumOperands() const;
    virtual bool IsFunction() const;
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




















// pdbx: 0x21DD8, 16 bytes, vtable 0x01930B70
class Asura_Any_Expression_Assign : public Asura_Any_Expression_Node {
public:
    virtual unsigned int GetTypeHash() const;
    static const unsigned int uCHUNK_VERSION;
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    virtual bool ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual bool Evaluate(Asura_Any_Type &xResult, const Asura_Any_Expression::Context &xContext) const;
    virtual unsigned int GetNumOperands() const;
    virtual bool IsFunction() const;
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
