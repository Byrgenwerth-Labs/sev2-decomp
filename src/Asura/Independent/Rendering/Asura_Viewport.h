#pragma once




















class Asura_Viewport {
public:
    // match: 0x00FB1C40
    static void Set(int iWidth, int iHeight)
    {
        if (iWidth != s_iWidth || iHeight != s_iHeight) {

            s_iHeight = iHeight;
            s_iWidth = iWidth;

            CentreX = static_cast<float>(iWidth / 2);
            CentreY = static_cast<float>(iHeight / 2);

            s_bChanged = true;
        }
    }
    // match: 0x00C101D0
    static int GetWidth()
    {
        return s_iWidth;
    }
    // match: 0x00B72D40
    static int GetHeight()
    {
        return s_iHeight;
    }
    // match: 0x00F80DF0
    static void ResetChanged() { s_bChanged = false; }
    // match: 0x00F80E30
    static bool HasChanged() { return s_bChanged; }
    static void SetChanged();

    static float CentreX;
    static float CentreY;

private:
    static int s_iHeight;
    static int s_iWidth;
    static bool s_bChanged;
};
