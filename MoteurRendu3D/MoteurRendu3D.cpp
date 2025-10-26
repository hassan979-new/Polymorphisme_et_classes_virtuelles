#include <iostream>
#include <memory>
#include <vector>
#include <cmath>
using namespace std;

struct Vec3
{
    float x;
    float y;
    float z;

    Vec3(float x = 0, float y = 0, float z = 0)
    {
        this->x = x;
        this->y = y;
        this->z = z;
    }

    Vec3 operator-(const Vec3 &autre) const
    {
        return Vec3(x - autre.x, y - autre.y, z - autre.z);
    }

    float point(const Vec3 &autre) const
    {
        return x * autre.x + y * autre.y + z * autre.z;
    }

    float longueur() const
    {
        return sqrt(pow(x, 2) + pow(y, 2) + pow(z, 2));
    }

    Vec3 normaliser() const
    {
        float dist = longueur();
        if (dist > 0)
        {
            return Vec3(x / dist, y / dist, z / dist);
        }
        else
        {
            return Vec3(0, 0, 0);
        }
    }
};

class Lumiere
{

public:
    virtual float intensite(const Vec3 &position) const = 0;

    virtual ~Lumiere() = default;
};

class LumiereDirectionnelle : public Lumiere
{
    Vec3 direction;
    float couleur;

public:
    LumiereDirectionnelle(const Vec3 &dir, float col)
    {
        direction = dir.normaliser();
        couleur = col;
    }

    float intensite(const Vec3 &position) const override
    {
        return couleur;
    }
};

class LumierePonctuelle : public Lumiere
{
    Vec3 position;
    float attenuation;

public:
    LumierePonctuelle(const Vec3 &pos, float att)
    {
        position = pos;
        attenuation = att;
    }

    float intensite(const Vec3 &point) const override
    {
        float distance = (point - position).longueur();
        return 1.0f / (1.0f + (attenuation * pow(distance, 2)));
    }
};

class LumiereSpot : public Lumiere
{
    Vec3 position;
    Vec3 direction;
    float angle; // en radians

public:
    LumiereSpot(const Vec3 &pos, const Vec3 &dir, float ang)
    {
        position = pos;
        direction = dir;
        angle = ang;
    }

    float intensite(const Vec3 &point) const override
    {
        Vec3 aPoint = (point - position).normaliser();
        float prodPoint = direction.point(aPoint);
        float thetha = acos(prodPoint);
        if (thetha < angle)
        {
            float distance = (point - position).longueur();
            return max(0.0f, prodPoint) / (1.0f + pow(distance, 2));
        }
        return 0.0f;
    }
};

float calculerEclairage(const Vec3 &point, const vector<unique_ptr<Lumiere>> &lumieres)
{
    float total = 0.0f;
    for (const auto &lumiere : lumieres)
    {
        total += lumiere->intensite(point);
    }

    return total;
}

int main()
{
    vector<unique_ptr<Lumiere>> lumieres;

    lumieres.push_back(make_unique<LumiereDirectionnelle>(Vec3(1, -1, 0), 0.8f));
    lumieres.push_back(make_unique<LumierePonctuelle>(Vec3(0, 0, 0), 0.1f));
    lumieres.push_back(make_unique<LumiereSpot>(Vec3(2, 2, 2), Vec3(-1, -1, -1), 0.5f));

    vector<Vec3> points = {
        Vec3(1, 0, 0),
        Vec3(0, 2, 1),
        Vec3(3, 3, 3)};

    for (const auto &p : points)
    {
        cout << "Éclairage au point (" << p.x << ", " << p.y << ", " << p.z << ") : "
                  << calculerEclairage(p, lumieres) << endl;
    }

    return 0;
}
