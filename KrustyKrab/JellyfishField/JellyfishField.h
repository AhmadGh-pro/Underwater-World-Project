#pragma once

// حقل القناديل (Jellyfish Fields) - Legacy OpenGL
class Model_3DS;

class JellyfishField
{
public:
    JellyfishField();

    void Update(float deltaTime);
    void Draw(bool nightMode) const;

private:
    struct Jellyfish
    {
        float x, y, z;   // مكان القنديل
        float size;
        float phase;     // حتى ما يتحركوا كلهم سوا
        bool  blue;
    };

    static const int COUNT = 90;
    static const int GRASS = 1200;

    Jellyfish jellies[COUNT];
    float grass[GRASS][3];   // x, z, الطول
    float time;
    mutable unsigned int staticList;   // Display List للأشياء الثابتة

    void DrawGround() const;
    void DrawRocks() const;
    void DrawCorals() const;
    void DrawGym() const;

    // الرياضي (من رسمنا) والموديل المحمّل
    float liftTime;
    bool lifting, keyWasDown, wasAtTop;
    mutable bool listenerNear, modelTried, greeted;
    mutable Model_3DS* model;
    mutable float modelScale, modelMinY;

    void UpdateAthlete(float deltaTime);
    void DrawAthlete() const;
    void DrawModel() const;
    void DrawGrass(bool nightMode) const;
    void DrawJellyfish(const Jellyfish& j, bool nightMode) const;
};