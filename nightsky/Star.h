#pragma once

/************************************************************************************************************
 * class   : CStar
 *
 * Abstract: This class is the abstraction of a star.  It holds the location in both cartesian and spherical
 *           polar coordinates as well as its physical properties.  This class also has the logic for drawing
 *           a star either on the native 2D-display or exporting it to a DXF format.  Finally, this class 
 *           has the logic to serialize the star information to an external file
 *
 * inherits: none
 *
 * Funcions:
 *
 * Written : Dec 2021 (gkhuber)
 ***********************************************************************************************************/


#include <iostream>
#include <ostream>
#include <fstream>

class CProjection;
class CDxfFileWrite;
class QGraphicsScene;
class QDataStream;
class QFile;


class CStar
{
public:
    CStar(void);
    CStar(float, float, float);
    ~CStar(void);

    double_t    X() {return m_x;}
    double_t    Y() {return m_y;}
    double_t    Z() {return m_z;}

    double_t   dist() { return m_dist; }
    void       dist(double_t d) { m_dist = d; }
    double_t   lat() { return m_lat; }
    void       lat(double_t l) { m_lat = l; }
    double     lon() { return m_lon; }
    void       lon(double_t l) { m_lon = l; }


    double_t  mass() const {return m_mass;}
    void      mass(double_t m) { m_mass = m; }
    double_t  lum() const  {return m_lum;}
    void      lum(double_t l) { m_lum = l; }
    double_t  temp() const {return m_temp;}
    void      temp(double_t t) { m_temp = t; }
    double_t  radius() const  {return m_radius;}
    void      radius(double_t r) { m_radius = r; }
    double_t  effLum() const { return m_effLum; }
    void      effLum(double_t l) { m_effLum = l; }
    int       type() const  {return m_type;}
    void      type(int t) { m_type = t; }

    void      draw(CProjection* pproj, CDxfFileWrite* pdxffile);
    void      draw(CProjection* pproj, QGraphicsScene*);
       
    void      serialize(int, std::ofstream*);

private:
  double_t   m_x;      // cartesian coordinates of star
  double_t   m_y;
  double_t   m_z;
    
  double_t   m_dist;    // distance from center, in ly
  double_t   m_lat;     // latitude of the star, in radians
  double_t   m_lon;     // longitude of the star, in radians

  int        m_type;     // type of star     0 = O, 1 = B, 2 = A, 3 =  F, 4 =  G, 5 =  K, 6 =  M
  double_t   m_mass;     // mass of the star, relative to sol
  double_t   m_radius;   // radius of star
  double_t   m_lum;      // brightness of the star -- used to set size on the maps.
  double_t   m_temp;     // temperature of the star -- used to set color on the maps.
  double_t   m_effLum;   // luminosity at the projection screen distance
};

std::ostream& operator<<(std::ostream&, const CStar&);