#pragma once
#include "projection.h"


class CMollweide : public CProjection
{
public:
    CMollweide(double_t);
    ~CMollweide(void);

    std::pair<int, int> convert(double_t, double_t);
    void drawGrid(CGrid*, QGraphicsScene*);
    void drawGrid(CGrid*, CDxfFileWrite* pdxffile);

private:
  double_t      m_fRadius;
  double_t      m_fCoeff;
  double_t      solveAux(double_t, double_t);
};

