#pragma once


class Model_3DS;

class JellyfishField
{
public:
    JellyfishField();

    void Update(float deltaTime);
    void Draw(bool nightMode) const;
    void Collide(float oldX, float oldZ, float& x, float& z) const;

private:
    struct Jellyfish
    {
        float x, y, z;
        float size;
        float phase;
        bool  blue;
        float speed;
    };

    static const int COUNT = 90;
    static const int GRASS = 1200;

    Jellyfish jellies[COUNT];
    float grass[GRASS][3];
    float time;
    mutable unsigned int staticList;

    void DrawGround() const;
    void DrawRocks() const;
    void DrawCorals() const;
    void DrawGym() const;
    void DrawSign() const;
    void UpdateIntroSound(float camX, float camZ, bool inGym) const;


    float liftTime;
    bool lifting, keyWasDown, wasAtTop;
    mutable bool listenerNear, modelTried, greeted;
    mutable Model_3DS* model;
    mutable float modelScale, modelMinY;

    mutable bool introActive;
    mutable unsigned long introStart;

    void UpdateAthlete(float deltaTime);
    void DrawAthlete() const;
    void DrawModel() const;
    void DrawGrass(bool nightMode) const;
    void DrawJellyfish(const Jellyfish& j, bool nightMode) const;
};