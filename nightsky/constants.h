#ifndef _constants_h_
#define _constants_h_

/************************************************************************************************************
 * class   : 
 *
 * Abstract: This header contains a number of useful constants used throughout the program
 *
 * inherits: none
 *
 * Funcions:
 *
 * Written : Dec 2021 (gkhuber)
 *           Jun 2024 modified from #DEFINE .... form to static const double_t .... form (gkhuber)
 ***********************************************************************************************************/


#include <cstdint>
#include <cmath>

static const double_t PI     = 3.141592653589793238463;
static const double_t HALFPI = 1.570796326794896619231;
static const double_t sqrt3  = 1.73205080756;
static const double_t RAD2DEG = 180.0 / PI;
static const double_t DEG2RAD = PI / 180.0;
static const double_t EPISILON = 2E-5;
static const double_t CNTSLICES = 13;   // todo: change these to 12
static const double_t CNTSEGMENTS = 13;

static const double_t TSOL = 5777;         // temperature of sun in kelvin

static const double_t PC2LY = 3.26156;     // one parsec (pc) = 3.26156 light years (ly)


#define  ID_LEN 4        // length of the ID string (nsky)

static const uint8_t MAJOR = 2;
static const uint8_t MINOR = 0;
static const uint16_t PATCH = 0;

static const int16_t testVal = 0x1234;

#define ENDIAN_L 0
#define ENDIAN_B 1

// parameters for use in export to dxf format
#define MSG_LEN 25
#define VERT_SPACING 30
#define TEXT_VOFFSET 3
#define TEXT_HOFFSET 20
#define TEXT_HEIGHT 10

#define LUM_BINS 8

static const double    scale[] = { 0.06, 0.12, 0.25, 0.37, 0.50, 0.75, 1.0, 1.5 };      // scale factors to set circle radius

#endif