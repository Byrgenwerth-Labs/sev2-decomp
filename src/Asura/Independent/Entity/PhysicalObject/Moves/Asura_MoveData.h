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

    virtual void Reset();
    void SetStartType(const StartType);
    StartType GetStartType() const;
    void SetParentMove(const Asura_Move *);
    const Asura_Move *GetParentMove() const;
    State GetState() const;
    bool IsWaiting() const;
    bool IsUpdating() const;
    bool IsFinished() const;

protected:
    Asura_MoveData();
    virtual ~Asura_MoveData();
    void ChangeState(const State);
    const Asura_Move *m_pxParentMove;

private:
    Asura_MoveData(const Asura_MoveData &);
    Asura_MoveData &operator=(const Asura_MoveData &);

#pragma warning(push)
#pragma warning(disable : 4201)
    union {
        unsigned int m_uMoveDataFlags;
        struct {
            unsigned int m_eStartType : 4;
            unsigned int m_eState : 4;
        };
    };
#pragma warning(pop)
};
