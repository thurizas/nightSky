#ifndef _common_h_
#define _common_h_

#include <cstdint>
#include <cmath>

struct point2d
{
	double_t  lat;
	double_t  lon;
};

struct point3d
{
	double_t   x;
	double_t   y;
	double_t   z;
};

struct point4d
{
	double_t  x;
	double_t  y;
	double_t  z;
	double_t  w;
};

struct hdr
{
	char hdr_id[8];         // 8 bytes - file identification string 4 bytes magic number, 1 byte version (major: high nybble, minor: low nybble), 1 byte byte order (0: little, 1: big), 2 bytes padding
	char hdr_display;       // 1 byte  - display mode this was saved under 0: mollweide, 1: orthographic
	char pad;               // 1 byte  - padding 
	uint16_t hdr_cbRecord;  // 2 bytes - size of a star record
	uint32_t hdr_cntStars;  // 4-bytes - number of records
	uint32_t hdr_offsetRcd; // 4-bytes - offset from beginning of file to first record
}; // 20 bytes total

struct star
{
	uint32_t star_ndx;             // 4-bytes
    double_t    star_radius;          // 4-bytes, radial distance
		double_t    star_theta;           // 4-bytes, theta component
		double_t    star_phi;             // 4-bytes, phi component
		double_t    star_mass;            // 4-bytes, mass of the star
    uint32_t star_type;            // 4-bytes, type of star
}; // 6 fields * 4-bytes/field = 24 bytes total




#endif