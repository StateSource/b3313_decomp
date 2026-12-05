#include <ultra64.h>
#include "sm64.h"
#include "geo_commands.h"

#include "make_const_nonconst.h"

#include "levels/10_C10/header.h"


// 0x02700E20
const GeoLayout geo_10_c10_0700E20[] = {
    /* B3313 GEO_CAMERA dist=160 far=120 near=160 fov=120 */
    /* B3313 geo op 04 len 04: 04 00 00 00 */
    /* B3313 geo op 0C len 04: 0c 00 00 00 */
    /* B3313 geo op 04 len 04: 04 00 00 00 */
    /* B3313 geo op 09 len 04: 09 00 00 64 */
    /* B3313 geo op 04 len 04: 04 00 00 00 */
    /* B3313 GEO_BACKGROUND color=0x0005 */
    /* B3313 geo op 05 len 04: 05 00 00 00 */
    /* B3313 geo op 05 len 04: 05 00 00 00 */
    /* B3313 geo op 0C len 04: 0c 01 00 00 */
    /* B3313 geo op 04 len 04: 04 00 00 00 */
    /* B3313 geo op 0A len 0C: 0a 01 00 2d 00 64 75 30 80 29 aa 3c */
    /* B3313 geo op 04 len 04: 04 00 00 00 */
    /* B3313 geo op 0F len 14: 0f 00 00 10 00 00 00 00 00 00 00 00 00 00 00 00 80 28 7d 30 */
    /* B3313 geo op 04 len 04: 04 00 00 00 */
    GEO_DISPLAY_LIST(/*layer*/ LAYER_TRANSPARENT, /*dl*/ dl_0625010),
    GEO_DISPLAY_LIST(/*layer*/ LAYER_ALPHA, /*dl*/ dl_06269D8),
    GEO_DISPLAY_LIST(/*layer*/ LAYER_DECAL, /*dl*/ dl_062AC30),
    /* B3313 geo op 17 len 04: 17 00 00 00 */
    /* B3313 geo op 18 len 08: 18 00 00 0b 80 27 61 d0 */
    /* B3313 geo op 18 len 08: 18 00 50 00 80 2d 10 4c */
    /* B3313 geo op 18 len 08: 18 00 50 01 80 2d 10 4c */
    /* B3313 geo op 18 len 08: 18 00 50 02 80 2d 10 4c */
    /* B3313 geo op 05 len 04: 05 00 00 00 */
    /* B3313 geo op 05 len 04: 05 00 00 00 */
    /* B3313 geo op 05 len 04: 05 00 00 00 */
    /* B3313 geo op 0C len 04: 0c 00 00 00 */
    /* B3313 geo op 04 len 04: 04 00 00 00 */
    /* B3313 geo op 18 len 08: 18 00 00 00 80 2c d1 e8 */
    /* B3313 geo op 05 len 04: 05 00 00 00 */
    /* B3313 geo op 05 len 04: 05 00 00 00 */
    GEO_END(),
};
