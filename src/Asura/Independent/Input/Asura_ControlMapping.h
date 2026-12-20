#pragma once

class Asura_Chunk_Stream;
class Asura_ControlMap;
class Asura_ControlMappingSetup;

enum ASURA_CONTROL_MAPPING_TYPES {
    ASURA_CONTROL_MAPPING_NONE = 0,
    ASURA_CONTROL_MAPPING_KEY = 1,
    ASURA_CONTROL_MAPPING_KEY_TAP = 2,
    ASURA_CONTROL_MAPPING_KEY_HOLD = 3,
    ASURA_CONTROL_MAPPING_AXIS = 4,
    ASURA_CONTROL_MAPPING_COMBO = 5,
    ASURA_CONTROL_MAPPING_CURSOR_POSITION = 6,
    ASURA_CONTROL_MAPPING_CURSOR_TAP = 7,
    ASURA_CONTROL_MAPPING_CURSOR_PRESS = 8,
    ASURA_CONTROL_MAPPING_CURSOR_PINCH = 9,
    ASURA_CONTROL_MAPPING_CURSOR_PAN = 10,
    ASURA_CONTROL_MAPPING_CURSOR_SWIPE = 11,
    ASURA_CONTROL_MAPPING_CURSOR_ROTATION = 12,
    ASURA_CONTROL_MAPPING_DEVICE_SHAKE = 13,
    ASURA_NUM_CONTROL_MAPPING_TYPES = 14
};

class Asura_ControlMapping {
public:
    enum KeyHoldType {
        ON_PRESS = 0,
        ON_RELEASE = 1,
        ON_DEBOUNCED_PRESS = 2,
        ON_DEBOUNCED_RELEASE = 3,
        MAX_KEY_HOLD_TYPES = 4
    };

private:
    Asura_ControlMapping(const Asura_ControlMapping &);
    Asura_ControlMapping();

public:
    Asura_ControlMapping(const Asura_ControlMappingSetup &);
    Asura_ControlMapping(const float);
    virtual ~Asura_ControlMapping();
    virtual void ResetValue() = 0;
    virtual void UpdateValue(const bool, float &) = 0;
    virtual ASURA_CONTROL_MAPPING_TYPES GetType() const;
    bool IsActive() const;
    virtual bool IsComboMapping() const;
    void SetScale(const float);
    float GetScale() const;
    void SetNextMapping(Asura_ControlMapping *);
    Asura_ControlMapping *GetNextMapping() const;
    virtual int GetControlID() const;
    virtual void SetControlID(int);
    virtual void SetOwner(Asura_ControlMap *);




































































    // match: 0x00FF8190
    void SetPauseWhileInactive(bool bPauseWhileInactive) { m_bPauseWhileInactive = bPauseWhileInactive; }
    // match: 0x00FFACA0
    bool GetPauseWhileInactive() const { return m_bPauseWhileInactive; }
    void SetIgnoreDeadZone(bool);
    // match: 0x00FFACF0
    bool GetIgnoreDeadZone() const { return m_bIgnoreDeadZone; }
    static const unsigned int uCURRENT_CHUNK_VERSION;
    virtual void WriteToChunkStream(Asura_Chunk_Stream &) const;
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &);

protected:
    float m_fScale;
    Asura_ControlMapping *m_pxNextMapping;
    Asura_ControlMap *m_pxOwner;
    union {
        unsigned int m_uFlags;
        struct {
            unsigned int m_bActive : 1;
            unsigned int m_bPauseWhileInactive : 1;
            unsigned int m_bIgnoreDeadZone : 1;
        };
    };

private:
    Asura_ControlMapping &operator=(const Asura_ControlMapping &);
};
