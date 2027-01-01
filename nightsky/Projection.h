#pragma once

/************************************************************************************************************
 * class   : CProjection
 *
 * Abstract: This class serves as the pure abstract parent class of all the projection classes.
 *
 * inherits: none
 *
 * Funcions:
 *
 * Written : Dec 2021 (gkhuber)
 ***********************************************************************************************************/


#include "Grid.h"
#include <map>

class QGraphicsScene;
class CDxfFileWrite;

class CProjection
{
public:
    CProjection(void);
    virtual ~CProjection(void);

    virtual std::pair<int, int> convert(double_t, double_t) = 0;
    virtual void drawGrid(CGrid*, QGraphicsScene*) = 0;
    virtual void drawGrid(CGrid*, CDxfFileWrite*) = 0;

};

