#pragma once

enum Asura_LocalisedText_Language {
    ASURA_LT_L_ENGLISH = 0,
    ASURA_LT_L_FRENCH = 1,
    ASURA_LT_L_GERMAN = 2,
    ASURA_LT_L_ITALIAN = 3,
    ASURA_LT_L_SPANISH = 4,
    ASURA_LT_L_RUSSIAN = 5,
    ASURA_LT_L_AMERICAN = 6,
    ASURA_LT_L_JAPANESE = 7,
    ASURA_LT_L_DUTCH = 8,
    ASURA_LT_L_PORTUGUESE = 9,
    ASURA_LT_L_DANISH = 10,
    ASURA_LT_L_FINNISH = 11,
    ASURA_LT_L_NORWEGIAN = 12,
    ASURA_LT_L_CZECH = 13,
    ASURA_LT_L_POLISH = 14,
    ASURA_LT_L_LANGUAGE4 = 27,
    ASURA_LT_L_LANGUAGE3 = 28,
    ASURA_LT_L_LANGUAGE2 = 29,
    ASURA_LT_L_LANGUAGE1 = 30,
    ASURA_LT_L_LANGUAGE0 = 31,
    ASURA_LT_L_NUM_LANGUAGES = 32
};

class Asura_LocalisedText {
public:
    static void Initialise(unsigned int);
    static void Shutdown();
    static Asura_LocalisedText_Language GetCurrentLanguage();
    static const char *GetTwoCharCodeForCurLang();
    static const char *GetTwoCharCodeForLang(Asura_LocalisedText_Language);
    static const char *GetNameForCurLang();
    static const char *GetNameForLang(Asura_LocalisedText_Language);
    static const char *const *GetLanguageNames();
};
