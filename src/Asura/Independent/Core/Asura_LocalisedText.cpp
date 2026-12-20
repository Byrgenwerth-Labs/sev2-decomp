#include "Core/Asura_LocalisedText.h"
#include "Interface/Asura_CommandConsole.h"

// data: 0x01A2CB40
static const char *g_aszTwoCharCodes[ASURA_LT_L_NUM_LANGUAGES] = {
    "en",
    "fr",
    "ge",
    "it",
    "sp",
    "ru",
    "am",
    "jp",
    "du",
    "po",
    "da",
    "fi",
    "no",
    "cz",
    "pl",
    "xx",
    "xx",
    "xx",
    "xx",
    "xx",
    "xx",
    "xx",
    "xx",
    "xx",
    "xx",
    "xx",
    "xx",
    "l4",
    "l3",
    "l2",
    "l1",
    "l0"
};

// data: 0x01A2CBC0
static const char *g_aszLangNames[ASURA_LT_L_NUM_LANGUAGES] = {
    "english",
    "french",
    "german",
    "italian",
    "spanish",
    "russian",
    "american",
    "japanese",
    "dutch",
    "portuguese",
    "danish",
    "finnish",
    "norwegian",
    "czech",
    "polish",
    "unused",
    "unused",
    "unused",
    "unused",
    "unused",
    "unused",
    "unused",
    "unused",
    "unused",
    "unused",
    "unused",
    "unused",
    "language4",
    "language3",
    "language2",
    "language1",
    "language0"
};

// data: 0x01A4839C
static unsigned int g_uCurrentLanguage = ASURA_LT_L_ENGLISH;



































// match: 0x00CA82F0
// Asura_LocalisedText::Initialise
void Asura_LocalisedText::Initialise(unsigned int uLanguage)
{
    ASURA_ASSERT(uLanguage < ASURA_LT_L_NUM_LANGUAGES, "Language index out-of-range!");
    g_uCurrentLanguage = uLanguage;



    Asura_CommandConsole::AddVar(L"GUIMenu.CurrentLanguage", &g_uCurrentLanguage, 0, ASURA_LT_L_NUM_LANGUAGES - 1);
}

// match: 0x00CA83B0
// Asura_LocalisedText::Shutdown
void Asura_LocalisedText::Shutdown()
{
}

// match: 0x00CA83E0
// Asura_LocalisedText::GetCurrentLanguage
Asura_LocalisedText_Language Asura_LocalisedText::GetCurrentLanguage()
{
    return static_cast<Asura_LocalisedText_Language>(g_uCurrentLanguage);
}

// match: 0x00CA8420
// Asura_LocalisedText::GetTwoCharCodeForCurLang
const char *Asura_LocalisedText::GetTwoCharCodeForCurLang()
{
    return g_aszTwoCharCodes[g_uCurrentLanguage];
}

// match: 0x00CA8460
// Asura_LocalisedText::GetTwoCharCodeForLang
const char *Asura_LocalisedText::GetTwoCharCodeForLang(Asura_LocalisedText_Language eLang)
{
    return g_aszTwoCharCodes[eLang];
}

// match: 0x00CA84A0
// Asura_LocalisedText::GetNameForCurLang
const char *Asura_LocalisedText::GetNameForCurLang()
{
    return g_aszLangNames[g_uCurrentLanguage];
}

// match: 0x00CA84E0
// Asura_LocalisedText::GetNameForLang
const char *Asura_LocalisedText::GetNameForLang(Asura_LocalisedText_Language eLang)
{
    return g_aszLangNames[eLang];
}

// match: 0x00CA8520
// Asura_LocalisedText::GetLanguageNames
const char *const *Asura_LocalisedText::GetLanguageNames()
{
    return g_aszLangNames;
}
