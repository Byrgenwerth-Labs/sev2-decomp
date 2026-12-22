#pragma once

class Asura_Move;

// vtable: 0x01953BF0
class Asura_MoveData {
public:
    enum StartType {
        START_IMMEDIATLY = 0,
        START_WHEN_ORIENTATION_COMPLETES = 1,
        START_WHEN_POSITION_COMPLETES = 2,
        START_WHEN_ANIMATION_COMPLETES = 3,
        MAX_START_TYPES = 4
    };
    enum State {
        WAITING = 0,
        STARTING = 1,
        UPDATING = 2,
        FINISHED = 3,
        MAX_STATES = 4
    };
















































    // match: 0x00E48C90
    virtual void Reset() { m_pxParentMove = NULL; }
    void SetStartType(const StartType);
    StartType GetStartType() const;
    void SetParentMove(const Asura_Move *);

    // match: 0x00E499F0
    const Asura_Move *GetParentMove() const { return m_pxParentMove; }
    State GetState() const;
    bool IsWaiting() const;
    bool IsUpdating() const;
    bool IsFinished() const;

protected:



    // match: 0x00E48C30
    Asura_MoveData() : m_pxParentMove(NULL), m_uMoveDataFlags(0u) {}
    // match: 0x00E48D50
    virtual ~Asura_MoveData() {}
    // match: 0x00E48FF0
    void ChangeState(const State eState) { m_eState = eState; }
    const Asura_Move *m_pxParentMove;

private:
    Asura_MoveData(const Asura_MoveData &);
    Asura_MoveData &operator=(const Asura_MoveData &);
    union {
        unsigned int m_uMoveDataFlags;
        struct {
            unsigned int m_eStartType : 4;
            unsigned int m_eState : 4;
        };
    };
};
