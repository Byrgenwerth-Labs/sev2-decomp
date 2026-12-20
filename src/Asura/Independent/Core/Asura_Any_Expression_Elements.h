#pragma once

#include "Blackboard/Asura_Blackboard_System.h"
#include "Blueprint/Asura_Blueprint_System.h"
#include "Core/Asura_Any_Expression.h"
#include "Core/Asura_Any_Type.h"

class Asura_Chunk_Stream;
class Asura_GuidAndUserData;

// pdbx: 0x21BDB, 20 bytes, vtable 0x01930D08
class Asura_Any_Expression_Constant : public Asura_Any_Expression_Node {
public:
    virtual unsigned int GetTypeHash() const;
    Asura_Any_Expression_Constant();
    virtual ~Asura_Any_Expression_Constant();
    virtual bool Evaluate(Asura_Any_Type &xResult, const Asura_Any_Expression::Context &xContext) const;
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    virtual bool ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual bool IsFunction() const;
    virtual bool IsValid(const Asura_Any_Expression::Context &xContext) const;
    virtual void GetRenderText(char *szRenderText, unsigned int uBufferSize, const Asura_Any_Expression::Context &xContext) const;
private:
    static const unsigned int uCHUNK_VERSION;
    /* 0x0010 */ Asura_Any_Type m_xValue;
};

// pdbx: 0x21BF4, 24 bytes, vtable 0x01930DF4
class Asura_Any_Expression_BBDVar : public Asura_Any_Expression_Node {
public:
    virtual unsigned int GetTypeHash() const;
    Asura_Any_Expression_BBDVar();
    virtual ~Asura_Any_Expression_BBDVar();
    virtual bool Evaluate(Asura_Any_Type &xResult, const Asura_Any_Expression::Context &xContext) const;
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    virtual bool ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual bool IsFunction() const;
    virtual bool IsValid(const Asura_Any_Expression::Context &xContext) const;
    bool GetBBDVarValue(Asura_Any_Type &xValue, const Asura_Any_Expression::Context &xContext) const;
    bool SetBBDVarValue(const Asura_Any_Type &xValue, const Asura_Any_Expression::Context &xContext) const;
    void GetBBDVarRef(Asura_Blackboard_Var_Ref &xBBDVar) const;
    virtual void GetRenderText(char *szRenderText, unsigned int uBufferSize, const Asura_Any_Expression::Context &xContext) const;
private:
    static const unsigned int uCHUNK_VERSION;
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

// pdbx: 0x21DC3, 16 bytes, vtable 0x01930F70
class Asura_Any_Expression_Blank : public Asura_Any_Expression_Node {
public:
    virtual unsigned int GetTypeHash() const;
    static const unsigned int uCHUNK_VERSION;
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    virtual bool ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    Asura_Any_Expression_Blank();
    virtual bool Evaluate(Asura_Any_Type &xResult, const Asura_Any_Expression::Context &xContext) const;
    virtual bool IsFunction() const;
    virtual bool IsValid(const Asura_Any_Expression::Context &xContext) const;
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

// pdbx: 0x21DF4, 56 bytes, vtable 0x01930FA0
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
    virtual unsigned int GetTypeHash() const;
    Asura_Any_Expression_Property();
    virtual bool Evaluate(Asura_Any_Type &xResult, const Asura_Any_Expression::Context &xContext) const;
    bool SetPropertyValue(const Asura_Any_Type &xValue, const Asura_Any_Expression::Context &xContext) const;
    virtual unsigned int GetNumOperands() const;
    virtual bool IsFunction() const;
    virtual bool IsValid(const Asura_Any_Expression::Context &xContext) const;
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    virtual bool ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void GetRenderText(char *szRenderText, unsigned int uBufferSize, const Asura_Any_Expression::Context &xContext) const;
private:
    bool GetProperty(const unsigned int uPropertyIndex, Asura_Any_Type &xValue, const Asura_Any_Type &xAdditionalData) const;
    bool SetPropertyValueFromSpecialGuid(const unsigned int uGuid, const Asura_Any_Type &xValue, const Asura_Any_Expression::Context &xContext) const;
    bool SetProperty(const unsigned int uPropertyIndex, const Asura_GuidAndUserData &xGAndUD, const Asura_Any_Type &xValue, const Asura_Any_Type &xAdditionalData) const;
    static const unsigned int uCURRENT_CHUNK_VERSION;
    /* 0x0010 */ unsigned int m_uPropertySource;
    /* 0x0014 */ unsigned int m_uInstanceGuid;
    /* 0x0018 */ Asura_Blackboard_Var_Ref m_xBBDVarRef;
    static const unsigned int uMAX_PROPERTIES;
    /* 0x0020 */ unsigned int m_auPropertyHashID[3];
    /* 0x002C */ Asura_Any_Types::Type m_aePropertyType[3];
public:
};

// pdbx: 0x21E0A, 28 bytes, vtable 0x01930FDC
class Asura_Any_Expression_BPParam : public Asura_Any_Expression_Node {
public:
    virtual unsigned int GetTypeHash() const;
    Asura_Any_Expression_BPParam();
    virtual bool Evaluate(Asura_Any_Type &xResult, const Asura_Any_Expression::Context &xContext) const;
    virtual unsigned int GetNumOperands() const;
    virtual bool IsFunction() const;
    virtual bool IsValid(const Asura_Any_Expression::Context &xContext) const;
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    virtual bool ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void GetRenderText(char *szRenderText, unsigned int uBufferSize, const Asura_Any_Expression::Context &xContext) const;
private:
    static const unsigned int uCHUNK_VERSION;
    /* 0x0010 */ Asura_Blueprint_Param_Reference m_xBPParamRef;
};
