#pragma once

namespace Asura_DebugOverlay_Alphabet {

struct Asura_AlphaCharacter {
    unsigned int m_uNumCoords1;
    const float *m_pfCoords1;
    unsigned int m_uNumCoords2;
    const float *m_pfCoords2;
};

const float pfCoordsA[12] = { 0.0f, 0.9f, 0.2f, 0.1f, 0.6f, 0.1f, 0.8f, 0.9f, 0.7f, 0.5f, 0.1f, 0.5f };
const float pfCoordsB[20] = { 0.0f, 0.1f, 0.6f, 0.1f, 0.8f, 0.3f, 0.8f, 0.5f, 0.0f, 0.5f, 0.6f, 0.5f, 0.8f, 0.7f, 0.8f, 0.9f, 0.0f, 0.9f, 0.0f, 0.1f };
const float pfCoordsC[8] = { 0.8f, 0.1f, 0.0f, 0.1f, 0.0f, 0.9f, 0.8f, 0.9f };
const float pfCoordsD[14] = { 0.0f, 0.1f, 0.6f, 0.1f, 0.8f, 0.3f, 0.8f, 0.7f, 0.6f, 0.9f, 0.0f, 0.9f, 0.0f, 0.1f };
const float pfCoordsE[14] = { 0.8f, 0.1f, 0.0f, 0.1f, 0.0f, 0.5f, 0.4f, 0.5f, 0.0f, 0.5f, 0.0f, 0.9f, 0.8f, 0.9f };
const float pfCoordsF[12] = { 0.8f, 0.1f, 0.0f, 0.1f, 0.0f, 0.5f, 0.4f, 0.5f, 0.0f, 0.5f, 0.0f, 0.9f };
const float pfCoordsG[12] = { 0.8f, 0.1f, 0.0f, 0.1f, 0.0f, 0.9f, 0.8f, 0.9f, 0.8f, 0.5f, 0.4f, 0.5f };
const float pfCoordsH[12] = { 0.0f, 0.1f, 0.0f, 0.9f, 0.0f, 0.5f, 0.8f, 0.5f, 0.8f, 0.1f, 0.8f, 0.9f };
const float pfCoordsI[12] = { 0.2f, 0.1f, 0.6f, 0.1f, 0.4f, 0.1f, 0.4f, 0.9f, 0.2f, 0.9f, 0.6f, 0.9f };
const float pfCoordsJ[12] = { 0.0f, 0.1f, 0.8f, 0.1f, 0.6f, 0.1f, 0.6f, 0.9f, 0.0f, 0.9f, 0.0f, 0.5f };
const float pfCoordsK[14] = { 0.0f, 0.1f, 0.0f, 0.5f, 0.8f, 0.1f, 0.0f, 0.5f, 0.8f, 0.9f, 0.0f, 0.5f, 0.0f, 0.9f };
const float pfCoordsL[6] = { 0.0f, 0.1f, 0.0f, 0.9f, 0.8f, 0.9f };
const float pfCoordsM[10] = { 0.0f, 0.9f, 0.0f, 0.1f, 0.4f, 0.5f, 0.8f, 0.1f, 0.8f, 0.9f };
const float pfCoordsN[8] = { 0.0f, 0.9f, 0.0f, 0.1f, 0.8f, 0.9f, 0.8f, 0.1f };
const float pfCoordsO[18] = { 0.2f, 0.1f, 0.6f, 0.1f, 0.8f, 0.3f, 0.8f, 0.7f, 0.6f, 0.9f, 0.2f, 0.9f, 0.0f, 0.7f, 0.0f, 0.3f, 0.2f, 0.1f };
const float pfCoordsP[10] = { 0.0f, 0.9f, 0.0f, 0.1f, 0.8f, 0.1f, 0.8f, 0.5f, 0.0f, 0.5f };
const float pfCoordsQ[20] = { 0.6f, 0.9f, 0.2f, 0.9f, 0.0f, 0.7f, 0.0f, 0.3f, 0.2f, 0.1f, 0.6f, 0.1f, 0.8f, 0.3f, 0.8f, 0.6f, 0.5f, 0.9f, 0.8f, 0.9f };
const float pfCoordsR[12] = { 0.0f, 0.9f, 0.0f, 0.1f, 0.8f, 0.1f, 0.8f, 0.5f, 0.0f, 0.5f, 0.8f, 0.9f };
const float pfCoordsS[16] = { 0.8f, 0.3f, 0.6f, 0.1f, 0.0f, 0.1f, 0.0f, 0.5f, 0.8f, 0.5f, 0.8f, 0.9f, 0.2f, 0.9f, 0.0f, 0.7f };
const float pfCoordsT[8] = { 0.8f, 0.1f, 0.0f, 0.1f, 0.4f, 0.1f, 0.4f, 0.9f };
const float pfCoordsU[8] = { 0.0f, 0.1f, 0.0f, 0.9f, 0.8f, 0.9f, 0.8f, 0.1f };
const float pfCoordsV[6] = { 0.0f, 0.1f, 0.4f, 0.9f, 0.8f, 0.1f };
const float pfCoordsW[10] = { 0.0f, 0.1f, 0.0f, 0.9f, 0.4f, 0.5f, 0.8f, 0.9f, 0.8f, 0.1f };
const float pfCoordsX[10] = { 0.0f, 0.1f, 0.8f, 0.9f, 0.4f, 0.5f, 0.8f, 0.1f, 0.0f, 0.9f };
const float pfCoordsY[10] = { 0.0f, 0.1f, 0.4f, 0.5f, 0.8f, 0.1f, 0.4f, 0.5f, 0.4f, 0.9f };
const float pfCoordsZ[8] = { 0.0f, 0.1f, 0.8f, 0.1f, 0.0f, 0.9f, 0.8f, 0.9f };
const float pfCoords0[22] = { 0.2f, 0.1f, 0.6f, 0.1f, 0.8f, 0.3f, 0.8f, 0.7f, 0.6f, 0.9f, 0.2f, 0.9f, 0.0f, 0.7f, 0.0f, 0.3f, 0.2f, 0.1f, 0.1f, 0.2f, 0.7f, 0.8f };
const float pfCoords1[10] = { 0.2f, 0.3f, 0.4f, 0.1f, 0.4f, 0.9f, 0.2f, 0.9f, 0.6f, 0.9f };
const float pfCoords2[12] = { 0.0f, 0.3f, 0.2f, 0.1f, 0.6f, 0.1f, 0.8f, 0.3f, 0.0f, 0.9f, 0.8f, 0.9f };
const float pfCoords3[22] = { 0.0f, 0.3f, 0.2f, 0.1f, 0.6f, 0.1f, 0.8f, 0.3f, 0.8f, 0.5f, 0.4f, 0.5f, 0.8f, 0.5f, 0.8f, 0.7f, 0.6f, 0.9f, 0.2f, 0.9f, 0.0f, 0.7f };
const float pfCoords4[8] = { 0.8f, 0.5f, 0.0f, 0.5f, 0.4f, 0.1f, 0.4f, 0.9f };
const float pfCoords5[12] = { 0.8f, 0.1f, 0.0f, 0.1f, 0.0f, 0.5f, 0.8f, 0.5f, 0.8f, 0.9f, 0.0f, 0.9f };
const float pfCoords6[16] = { 0.8f, 0.1f, 0.0f, 0.5f, 0.0f, 0.7f, 0.2f, 0.9f, 0.6f, 0.9f, 0.8f, 0.7f, 0.6f, 0.5f, 0.0f, 0.5f };
const float pfCoords7[6] = { 0.0f, 0.1f, 0.8f, 0.1f, 0.0f, 0.9f };
const float pfCoords8[20] = { 0.4f, 0.5f, 0.0f, 0.3f, 0.0f, 0.1f, 0.8f, 0.1f, 0.8f, 0.3f, 0.0f, 0.7f, 0.0f, 0.9f, 0.8f, 0.9f, 0.8f, 0.7f, 0.4f, 0.5f };
const float pfCoords9[16] = { 0.0f, 0.9f, 0.8f, 0.5f, 0.8f, 0.3f, 0.6f, 0.1f, 0.2f, 0.1f, 0.0f, 0.3f, 0.2f, 0.5f, 0.8f, 0.5f };
const float pfCoordsDot[4] = { 0.2f, 0.8f, 0.3f, 0.8f };
const float pfCoordsQuestion[12] = { 0.2f, 0.2f, 0.2f, 0.1f, 0.6f, 0.1f, 0.6f, 0.4f, 0.2f, 0.4f, 0.2f, 0.6f };
const float pfCoordsComma[4] = { 0.2f, 0.8f, 0.4f, 0.6f };
const float pfCoordsColon[4] = { 0.2f, 0.2f, 0.3f, 0.2f };
const float pfCoordsDash[4] = { 0.1f, 0.5f, 0.9f, 0.5f };
const float pfCoordsPlus[4] = { 0.5f, 0.1f, 0.5f, 0.9f };
const float pfCoordsForwardSlash[4] = { 0.1f, 0.9f, 0.9f, 0.1f };
const float pfCoordsEquals[4] = { 0.1f, 0.2f, 0.9f, 0.2f };
const float pfCoordsError[10] = { 0.2f, 0.2f, 0.6f, 0.2f, 0.6f, 0.6f, 0.2f, 0.6f, 0.2f, 0.2f };
const float pfCoordsQuote[4] = { 0.2f, 0.2f, 0.2f, 0.5f };
const float pfCoordsDoubleQuote[4] = { 0.6f, 0.2f, 0.6f, 0.5f };
const float pfCoordsOpenBracket[8] = { 0.6f, 0.1f, 0.4f, 0.3f, 0.4f, 0.7f, 0.6f, 0.9f };
const float pfCoordsOpenSquareBracket[8] = { 0.6f, 0.1f, 0.3f, 0.1f, 0.3f, 0.9f, 0.6f, 0.9f };
const float pfCoordsCloseBracket[8] = { 0.2f, 0.1f, 0.4f, 0.3f, 0.4f, 0.7f, 0.2f, 0.9f };
const float pfCoordsCloseSquareBracket[8] = { 0.2f, 0.1f, 0.5f, 0.1f, 0.5f, 0.9f, 0.2f, 0.9f };
const float pfCoordsUnderscore[4] = { 0.1f, 0.9f, 0.9f, 0.9f };
const float pfCoordsGreaterThan[6] = { 0.2f, 0.2f, 0.7f, 0.5f, 0.2f, 0.9f };
const float pfCoordsLessThan[6] = { 0.8f, 0.2f, 0.3f, 0.5f, 0.8f, 0.9f };

const Asura_AlphaCharacter pxChars[128] = {
    { 5, pfCoordsError, 0, NULL },
    { 5, pfCoordsError, 0, NULL },
    { 5, pfCoordsError, 0, NULL },
    { 5, pfCoordsError, 0, NULL },
    { 5, pfCoordsError, 0, NULL },
    { 5, pfCoordsError, 0, NULL },
    { 5, pfCoordsError, 0, NULL },
    { 5, pfCoordsError, 0, NULL },
    { 5, pfCoordsError, 0, NULL },
    { 5, pfCoordsError, 0, NULL },
    { 5, pfCoordsError, 0, NULL },
    { 5, pfCoordsError, 0, NULL },
    { 5, pfCoordsError, 0, NULL },
    { 5, pfCoordsError, 0, NULL },
    { 5, pfCoordsError, 0, NULL },
    { 5, pfCoordsError, 0, NULL },
    { 5, pfCoordsError, 0, NULL },
    { 5, pfCoordsError, 0, NULL },
    { 5, pfCoordsError, 0, NULL },
    { 5, pfCoordsError, 0, NULL },
    { 5, pfCoordsError, 0, NULL },
    { 5, pfCoordsError, 0, NULL },
    { 5, pfCoordsError, 0, NULL },
    { 5, pfCoordsError, 0, NULL },
    { 5, pfCoordsError, 0, NULL },
    { 5, pfCoordsError, 0, NULL },
    { 5, pfCoordsError, 0, NULL },
    { 5, pfCoordsError, 0, NULL },
    { 5, pfCoordsError, 0, NULL },
    { 5, pfCoordsError, 0, NULL },
    { 5, pfCoordsError, 0, NULL },
    { 5, pfCoordsError, 0, NULL },
    { 0, NULL, 0, NULL },
    { 5, pfCoordsError, 0, NULL },
    { 2, pfCoordsQuote, 2, pfCoordsDoubleQuote },
    { 5, pfCoordsError, 0, NULL },
    { 5, pfCoordsError, 0, NULL },
    { 5, pfCoordsError, 2, pfCoordsForwardSlash },
    { 5, pfCoordsError, 0, NULL },
    { 2, pfCoordsQuote, 0, NULL },
    { 4, pfCoordsOpenBracket, 0, NULL },
    { 4, pfCoordsCloseBracket, 0, NULL },
    { 5, pfCoordsError, 0, NULL },
    { 2, pfCoordsPlus, 2, pfCoordsDash },
    { 2, pfCoordsComma, 0, NULL },
    { 2, pfCoordsDash, 0, NULL },
    { 2, pfCoordsDot, 0, NULL },
    { 2, pfCoordsForwardSlash, 0, NULL },
    { 11, pfCoords0, 0, NULL },
    { 5, pfCoords1, 0, NULL },
    { 6, pfCoords2, 0, NULL },
    { 11, pfCoords3, 0, NULL },
    { 4, pfCoords4, 0, NULL },
    { 6, pfCoords5, 0, NULL },
    { 8, pfCoords6, 0, NULL },
    { 3, pfCoords7, 0, NULL },
    { 10, pfCoords8, 0, NULL },
    { 8, pfCoords9, 0, NULL },
    { 2, pfCoordsColon, 2, pfCoordsDot },
    { 2, pfCoordsColon, 2, pfCoordsComma },
    { 3, pfCoordsLessThan, 0, NULL },
    { 2, pfCoordsDash, 2, pfCoordsEquals },
    { 3, pfCoordsGreaterThan, 0, NULL },
    { 6, pfCoordsQuestion, 2, pfCoordsDot },
    { 5, pfCoordsError, 0, NULL },
    { 6, pfCoordsA, 0, NULL },
    { 10, pfCoordsB, 0, NULL },
    { 4, pfCoordsC, 0, NULL },
    { 7, pfCoordsD, 0, NULL },
    { 7, pfCoordsE, 0, NULL },
    { 6, pfCoordsF, 0, NULL },
    { 6, pfCoordsG, 0, NULL },
    { 6, pfCoordsH, 0, NULL },
    { 6, pfCoordsI, 0, NULL },
    { 6, pfCoordsJ, 0, NULL },
    { 7, pfCoordsK, 0, NULL },
    { 3, pfCoordsL, 0, NULL },
    { 5, pfCoordsM, 0, NULL },
    { 4, pfCoordsN, 0, NULL },
    { 9, pfCoordsO, 0, NULL },
    { 5, pfCoordsP, 0, NULL },
    { 10, pfCoordsQ, 0, NULL },
    { 6, pfCoordsR, 0, NULL },
    { 8, pfCoordsS, 0, NULL },
    { 4, pfCoordsT, 0, NULL },
    { 4, pfCoordsU, 0, NULL },
    { 3, pfCoordsV, 0, NULL },
    { 5, pfCoordsW, 0, NULL },
    { 5, pfCoordsX, 0, NULL },
    { 5, pfCoordsY, 0, NULL },
    { 4, pfCoordsZ, 0, NULL },
    { 4, pfCoordsOpenSquareBracket, 0, NULL },
    { 5, pfCoordsError, 0, NULL },
    { 4, pfCoordsCloseSquareBracket, 0, NULL },
    { 5, pfCoordsError, 0, NULL },
    { 2, pfCoordsUnderscore, 0, NULL },
    { 5, pfCoordsError, 0, NULL },
    { 6, pfCoordsA, 0, NULL },
    { 10, pfCoordsB, 0, NULL },
    { 4, pfCoordsC, 0, NULL },
    { 7, pfCoordsD, 0, NULL },
    { 7, pfCoordsE, 0, NULL },
    { 6, pfCoordsF, 0, NULL },
    { 6, pfCoordsG, 0, NULL },
    { 6, pfCoordsH, 0, NULL },
    { 6, pfCoordsI, 0, NULL },
    { 6, pfCoordsJ, 0, NULL },
    { 7, pfCoordsK, 0, NULL },
    { 3, pfCoordsL, 0, NULL },
    { 5, pfCoordsM, 0, NULL },
    { 4, pfCoordsN, 0, NULL },
    { 9, pfCoordsO, 0, NULL },
    { 5, pfCoordsP, 0, NULL },
    { 10, pfCoordsQ, 0, NULL },
    { 6, pfCoordsR, 0, NULL },
    { 8, pfCoordsS, 0, NULL },
    { 4, pfCoordsT, 0, NULL },
    { 4, pfCoordsU, 0, NULL },
    { 3, pfCoordsV, 0, NULL },
    { 5, pfCoordsW, 0, NULL },
    { 5, pfCoordsX, 0, NULL },
    { 5, pfCoordsY, 0, NULL },
    { 4, pfCoordsZ, 0, NULL },
    { 5, pfCoordsError, 0, NULL },
    { 5, pfCoordsError, 0, NULL },
    { 5, pfCoordsError, 0, NULL },
    { 5, pfCoordsError, 0, NULL },
    { 5, pfCoordsError, 0, NULL },
};

}
