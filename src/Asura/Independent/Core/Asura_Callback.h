#pragma once

#include "Core/Asura_MemoryManagement_DebugOff.h"
#include <new>

// guess: template parameter names are absent from the PDB.
template<class R> class Asura_Callback_Base;

template<class R>
class Asura_Callback_Wrapper {
public:
    Asura_Callback_Wrapper();
    Asura_Callback_Wrapper(const Asura_Callback_Base<R> *);
    Asura_Callback_Wrapper(const Asura_Callback_Base<R> &);
    Asura_Callback_Wrapper(const Asura_Callback_Wrapper &);
    const Asura_Callback_Wrapper &operator=(const Asura_Callback_Wrapper &);
    ~Asura_Callback_Wrapper();
    bool operator==(const Asura_Callback_Wrapper &) const;
    void SetCallback(const Asura_Callback_Base<R> *);
    const Asura_Callback_Base<R> *GetCallback() const;
    bool IsValid() const;
    bool IsNull() const;
    void MakeNull();
    R Execute() const;

private:
    Asura_Callback_Base<R> *m_pxCallback;
};

#include "Core/Asura_MemoryManagement_DebugOn.h"
