#ifndef _ecliptic_h_
#define _ecliptic_h_

/************************************************************************************************************
 * class   : ecliptic
 *
 * Abstract:
 *
 * inherits: none
 *
 * Funcions:
 *
 * Written : Dec 2027 (gkhuber) 
 ***********************************************************************************************************/

#include <cmath>
#include <cstdint>

#include <vector>

#include "common.h"

class CProjection;
class CDxfFileWrite;
class QGraphicsScene;

class ecliptic
{
public:
  ecliptic(double_t, double_t, double_t, double_t, double_t, double_t, int32_t);
  ~ecliptic();

  void draw(CProjection* pproj, QGraphicsScene*);
  void draw(CProjection* pproj, CDxfFileWrite* pdxffile);

private:
  void generateOrbitalPath();

  std::array<double_t, 16> mat4prod(std::array<double_t, 16> mat1, std::array<double_t, 16> mat2);
  struct point4d matVecProd(std::array<double_t, 16> mat, struct point4d pt);

  double_t   m_semiMajor;          // semi-major axis of planet
  double_t   m_ecc;                // eccentricity of planets orbit
  double_t   m_RAAN;               // right-ascention of ascending node
  double_t   m_inclin;             // inclination of orbital plane
  double_t   m_argPeriapsis;       // argument of periapsis in radians
  double_t   m_obliq;              // obliquity of planet
  int32_t    m_projR;              // radius of the projection surface
  std::vector<point2d>  orbitPts;  // points on planet's orbit 
};


#endif

