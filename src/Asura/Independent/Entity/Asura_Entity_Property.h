#pragma once
class Asura_Any_Type;
template <typename T1, typename T2, typename T3> class Asura_Callback_Base_2Arg;
template <typename T1, typename T2, typename T3, typename T4, typename T5> class Asura_Callback_Base_4Arg;
template <typename T1, typename T2, typename T3> class Asura_Callback_Wrapper_2Arg;
template <typename T1, typename T2, typename T3, typename T4, typename T5> class Asura_Callback_Wrapper_4Arg;
class Asura_String;
// guess: its header (that of the enumerator that takes the flags)
namespace Asura_Ent_Prop {
    enum VisibilityFlags {
        VIS_BT = 1,
        VIS_STATIC_MESSAGES = 2,
    };
    enum AccessFlags {
        CAN_READ = 1,
        CAN_WRITE = 2,
    };
}
const unsigned int ASURA_ENT_PROP_BP_PARAM = 329191339u;
const unsigned int ASURA_ENT_PROP_POSITION = 0x02A6AF24;
// vtable: 0x019480A0
class Asura_Ent_Prop_Enumerator {
public:
    // match: 0x00D87FC0
    Asura_Ent_Prop_Enumerator() {}
private:
    Asura_Ent_Prop_Enumerator(const Asura_Ent_Prop_Enumerator &);
public:
    // match: 0x00D88100
    virtual ~Asura_Ent_Prop_Enumerator() {} // vtable +0x00
    // match: 0x00D87EC0
    virtual void BeginEnumeration() {} // vtable +0x04
    // match: 0x00D88010
    virtual void Enumerate(const unsigned int uPropertyHashID, const Asura_Any_Type &xValue, const unsigned int uVisFlags, const unsigned int uAccessFlags, const Asura_String &xName, const Asura_String &xDescription) {} // vtable +0x0C
    // match: 0x00D88050
    virtual void Enumerate(const unsigned int uPropertyHashID, const Asura_Any_Type &xValue, const Asura_Any_Type &xAdditionalData, const unsigned int uVisFlags, const unsigned int uAccessFlags, const Asura_String &xName, const Asura_String &xDescription, const Asura_String &xADName, const Asura_String &xADDescription) {} // vtable +0x08
    // match: 0x00D87F00
    virtual void EndEnumeration() {} // vtable +0x10
private:
    Asura_Ent_Prop_Enumerator &operator=(const Asura_Ent_Prop_Enumerator &);
};
// pdbx: 0x1C34, 1 bytes
class Asura_Property_Interface {
public:
    static bool GetProperty(const unsigned int uGuid, const unsigned int uProperty, Asura_Any_Type &xOutputValue, const Asura_Any_Type &xAdditionalData);
    static bool SetProperty(const unsigned int uGuid, const unsigned int uProperty, const Asura_Any_Type &xValueToSet, const Asura_Any_Type &xAdditionalData);
    static void SetProjectGetCallback(const Asura_Callback_Base_4Arg<bool,unsigned int const ,unsigned int const ,Asura_Any_Type &,Asura_Any_Type const &> &xCallback);
    static void SetProjectSetCallback(const Asura_Callback_Base_4Arg<bool,unsigned int const ,unsigned int const ,Asura_Any_Type const &,Asura_Any_Type const &> &);
    static void EnumerateProperties(const unsigned int uGuid, Asura_Ent_Prop_Enumerator &xEnumerator);
    static void SetProjectEnumerateCallback(const Asura_Callback_Base_2Arg<void,unsigned int const ,Asura_Ent_Prop_Enumerator &> &xCallback);
private:
    static Asura_Callback_Wrapper_4Arg<bool,unsigned int const ,unsigned int const ,Asura_Any_Type &,Asura_Any_Type const &> s_xGetCallback;
    static Asura_Callback_Wrapper_4Arg<bool,unsigned int const ,unsigned int const ,Asura_Any_Type const &,Asura_Any_Type const &> s_xSetCallback;
    static Asura_Callback_Wrapper_2Arg<void,unsigned int const ,Asura_Ent_Prop_Enumerator &> s_xEnumerateCallback;
};
