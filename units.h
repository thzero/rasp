
#ifndef UNITS_H

#define UNITS_H              1

#define  UNITS_NONE          0
#define  UNITS_BYTE          1
#define  UNITS_INTEGER       2
#define  UNITS_LONG          3
#define  UNITS_FLOAT         4
#define  UNITS_DOUBLE        5
#define  UNITS_LOGICAL       6
#define  UNITS_STRING        7
#define  UNITS_FILENAME      8

#define  UNITS_TIME          1
#define  UNITS_LENGTH        2
#define  UNITS_MASS          3
#define  UNITS_TEMP          4
#define  UNITS_PRESS         5
#define  UNITS_ANGLE         6
#define  UNITS_EXISTS        7

#define  MAXUNITLEN         31
#define  U_NONE              0

   typedef struct Units
   {
      char  * Tag ;
      int    Type ;
      double Conv ;
      char  * Sym ;
   }  Units ;

#ifdef UNITS_C

#define  U_M_KG      1
#define  U_M_GM      2
#define  U_M_LB      3
#define  U_M_OZ      4

   Units MassUnit [ ] =
   {
      "none"           , U_NONE ,   1.00        ,  "Kg" ,
      "kilograms"      , U_M_KG ,   1.00        ,  "Kg" ,
      "kgs"            , U_M_KG ,   1.00        ,  "Kg" ,
      "grams"          , U_M_GM ,   0.001       ,  "gm" ,
      "gms"            , U_M_GM ,   0.001       ,  "gm" ,
      "pounds"         , U_M_LB ,   0.45359237  ,  "lb" ,
      "lbs"            , U_M_LB ,   0.45359237  ,  "lb" ,
      "ounces"         , U_M_OZ ,   0.028349523 ,  "lb" ,
      "ozs"            , U_M_OZ ,   0.028349523 ,  "lb" ,
   } ;

#define  NUM_MASSUNITS   ( sizeof ( MassUnit ) / sizeof ( Units ))

#define  U_L_METER   1
#define  U_L_DM      2
#define  U_L_CM      3
#define  U_L_MM      4
#define  U_L_FT      5
#define  U_L_IN      6

   Units LenUnit [ ] =
   {
      "none"           , U_NONE     ,  1.00     ,  "m"  ,
      "meters"         , U_L_METER  ,  1.00     ,  "m"  ,
      "ms"             , U_L_METER  ,  1.00     ,  "m"  ,
      "decimeters"     , U_L_DM     ,  0.10     ,  "dm" ,
      "dms"            , U_L_DM     ,  0.01     ,  "dm" ,
      "centimeters"    , U_L_CM     ,  0.01     ,  "cm" ,
      "cms"            , U_L_CM     ,  0.01     ,  "cm" ,
      "millimeters"    , U_L_MM     ,  0.001    ,  "mm" ,
      "mms"            , U_L_MM     ,  0.001    ,  "mm" ,
      "feet"           , U_L_FT     ,  0.3048   ,  "ft" ,
      "foot"           , U_L_FT     ,  0.3048   ,  "ft" ,
      "fts"            , U_L_FT     ,  0.3048   ,  "ft" ,
      "inches"         , U_L_IN     ,  0.0254   ,  "in" ,
      "ins"            , U_L_IN     ,  0.0254   ,  "in" ,
   } ;

#define  NUM_LENUNITS   ( sizeof ( LenUnit ) / sizeof ( Units ))

#define  U_T_KELVIN  1
#define  U_T_F       2
#define  U_T_C       3
#define  U_T_R       4

   Units TempUnit [ ] =
   {
      "none"           , U_NONE     ,  1.00  ,  "K" ,
      "kelvins"        , U_T_KELVIN ,  1.00  ,  "K" ,
      "ks"             , U_T_KELVIN ,  1.00  ,  "K" ,
      "farenheits"     , U_T_F      ,  1.00  ,  "F" ,
      "fs"             , U_T_F      ,  1.00  ,  "F" ,
      "celciuses"      , U_T_C      ,  1.00  ,  "C" ,
      "centigrades"    , U_T_C      ,  1.00  ,  "C" ,
      "cs"             , U_T_C      ,  1.00  ,  "C" ,
      "rankines"       , U_T_R      ,  1.00  ,  "R" ,
      "r"              , U_T_R      ,  1.00  ,  "R" ,
   } ;

#define  NUM_TEMPUNITS   ( sizeof ( TempUnit ) / sizeof ( Units ))

#define  U_P_INHG    1
#define  U_P_MMHG    2
#define  U_P_MB      3
#define  U_P_PA      4
#define  U_P_KPA     5
#define  U_P_PSI     6

   Units PressUnit [ ] =
   {
      "none"           , U_NONE     ,  1.00           , "inHg" ,
      "pascals"        , U_P_PA     ,  1.00           , "Pa"   ,
      "pas"            , U_P_PA     ,  1.00           , "Pa"   ,
      "inch-mercury"   , U_P_INHG   ,  3386.386725364 , "inHg" ,
      "inches-mercury" , U_P_INHG   ,  3386.386725364 , "inHg" ,
      "ins-hg"         , U_P_INHG   ,  3386.386725364 , "inHg" ,
      "in-hgs"         , U_P_INHG   ,  3386.386725364 , "inHg" ,
      "inhgs"          , U_P_INHG   ,  3386.386725364 , "inHg" ,
      "inmercury"      , U_P_INHG   ,  3386.386725364 , "inHg" ,
      "millimeters"    , U_P_MMHG   ,  133.3223120222 , "mmHg" ,
      "mms-hg"         , U_P_MMHG   ,  133.3223120222 , "mmHg" ,
      "mm-hgs"         , U_P_MMHG   ,  133.3223120222 , "mmHg" ,
      "mms"            , U_P_MMHG   ,  133.3223120222 , "mmHg" ,
      "torrs"          , U_P_MMHG   ,  133.3223120222 , "mmHg" ,
      "millibars"      , U_P_MB     ,  100.00         , "mb"   ,
      "mbs"            , U_P_MB     ,  100.00         , "mb"   ,
      "kilopascals"    , U_P_KPA    ,  1000.00        , "KPa"  ,
      "kpas"           , U_P_KPA    ,  1000.00        , "KPa"  ,
      "kps"            , U_P_KPA    ,  1000.00        , "KPa"  ,
      "pounds"         , U_P_PSI    ,  6894.744825494 , "PSI"  ,
      "psi"            , U_P_PSI    ,  6894.744825494 , "PSI"  ,
      "lbs"            , U_P_PSI    ,  6894.744825494 , "PSI"  ,
   } ;

#define  NUM_PRESSUNITS   ( sizeof ( PressUnit ) / sizeof ( Units ))

#define  U_t_SEC     1
#define  U_t_MS      2
#define  U_t_US      3
#define  U_t_MIN     4
#define  U_t_HR      5

   Units TimeUnit [ ] =
   {
      "none"           , U_NONE     ,  1.00                  , "sec"   ,
      "seconds"        , U_t_SEC    ,  1.00                  , "sec"   ,
      "secs"           , U_t_SEC    ,  1.00                  , "sec"   ,
      "ss"             , U_t_SEC    ,  1.00                  , "sec"   ,
      "milliseconds"   , U_t_MS     ,  0.001                 , "msec"  ,
      "msecs"          , U_t_MS     ,  0.001                 , "msec"  ,
      "mss"            , U_t_MS     ,  0.001                 , "msec"  ,
      "microseconds"   , U_t_US     ,  0.000001              , "usec"  ,
      "usecs"          , U_t_US     ,  0.000001              , "usec"  ,
      "uss"            , U_t_US     ,  0.000001              , "usec"  ,
      "minutes"        , U_t_MIN    ,  0.0166666666666667    , "min"   ,
      "mins"           , U_t_MIN    ,  0.0166666666666667    , "min"   ,
      "hours"          , U_t_HR     ,  0.0002777777777777778 , "hr"    ,
      "hrs"            , U_t_HR     ,  0.0002777777777777778 , "hr"    ,
   } ;

#define  NUM_TIMEUNITS   ( sizeof ( TimeUnit ) / sizeof ( Units ))

#define  U_A_RAD     1
#define  U_A_DEG     2
#define  U_A_GRAD    3

   Units AngleUnit [ ] =
   {
      "none"         , U_NONE   ,   1.00             ,  "rad"  ,
      "radians"      , U_A_RAD  ,   1.00             ,  "rad"  ,
      "rads"         , U_A_RAD  ,   1.00             ,  "rad"  ,
      "degrees"      , U_A_DEG  ,   0.01745329251994 ,  "deg"  ,
      "degs"         , U_A_DEG  ,   0.01745329251994 ,  "deg"  ,
      "gradians"     , U_A_GRAD ,   0.01570796326795 ,  "grad" ,
      "grads"        , U_A_GRAD ,   0.01570796326795 ,  "grad" ,
   } ;

#define  NUM_ANGLEUNITS   ( sizeof ( AngleUnit ) / sizeof ( Units ))

   int UnitsError ;

   char * UnitsErrorTab [] =
   {
      "no error" ,
      "unknown unit type",
      "unknown unit tag",
   } ;

   struct Units * GetUnitLine ( int, char * ) ;

   double Unit2Unit ( int, double, char *, char * ) ;

   /* int GetUnitElem ( char * , Units *, int ) ;  /* real prototype */
   int GetUnitElem ( ) ;                          /* make gcc shut up */

   double ConvDUnit ( int, double, char * ) ;

   char * UnitLabel ( int, char * ) ;

#else

   extern int UnitsError ;

   extern char * UnitsErrorTab [] ;

   /* extern struct Units * GetUnitLine ( int, char * ) ; /* hidden */

   extern double Unit2Unit ( int, double, char *, char * ) ;

   /* extern int GetUnitElem ( char * , Units *, int ) ;  /* hidden */

   extern double ConvDUnit ( int, double, char * ) ;

   extern char * UnitLabel ( int, char * ) ;

#endif

#endif
