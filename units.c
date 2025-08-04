#include <stdio.h>
#include <ctype.h>
#include <string.h>
#include <math.h>

#define  UNITS_C

#include "parse.h"
#include "units.h"

/* -------------------------------------------------------------- */
struct Units * GetUnitLine ( UnitType, InpUnit )
/* -------------------------------------------------------------- */
   int        UnitType ;
   char     * InpUnit ;
/* -------------------------------------------------------------- */
{
   int i ;
   int lth ;

   struct Units * RetPtr = ( struct Units * ) NULL ;

   struct Units * TmpPtr ;

   int   TmpNum = 0 ;

   char Work [ MAXUNITLEN + 1 ] ;

   UnitsError = 0 ;

   if (( lth = strlen ( InpUnit )) == 0 )
   {
      UnitsError = 2 ;
      return ( RetPtr ) ;
   }

   strncpy ( Work, InpUnit, MAXUNITLEN ) ;

   ToLower ( Work ) ;

   switch ( UnitType )
   {
      case UNITS_TEMP :
         TmpPtr = TempUnit ;
         TmpNum = NUM_TEMPUNITS ;
         break ;
      case UNITS_MASS :
         TmpPtr = MassUnit ;
         TmpNum = NUM_MASSUNITS ;
         break ;
      case UNITS_LENGTH :
         TmpPtr = LenUnit ;
         TmpNum = NUM_LENUNITS ;
         break ;
      case UNITS_TIME :
         TmpPtr = TimeUnit ;
         TmpNum = NUM_TIMEUNITS ;
         break ;
      case UNITS_PRESS :
         TmpPtr = PressUnit ;
         TmpNum = NUM_PRESSUNITS ;
         break ;
      case UNITS_ANGLE :
         TmpPtr = AngleUnit ;
         TmpNum = NUM_ANGLEUNITS ;
         break ;
      default:
         UnitsError = 1 ;
         return ( RetPtr ) ;
   } ;

   for ( i = 1 ; i < TmpNum ; i ++ )
      if ( strncmp ( TmpPtr [i].Tag, Work, lth ) == 0 )
          return ( & TmpPtr [i] ) ;

   UnitsError = 2 ;
   return ( RetPtr ) ;
}

/* -------------------------------------------------------------- */
double Unit2Unit ( UnitType, InNumber, InpUnit, OutUnit )
/* -------------------------------------------------------------- */
   int      UnitType ;
   double   InNumber ;
   char   * InpUnit ;
   char   * OutUnit ;
/* -------------------------------------------------------------- */
{

   struct   Units * UnitLine ;

   double   Multiplier = 0.00 ;

   if (( UnitLine = GetUnitLine ( UnitType, InpUnit )) ==
         (struct Units *) NULL )
             return  ( 0 ) ;

   if ( UnitType == UNITS_TEMP )
   {
      if ( UnitLine->Type == U_T_C )
         InNumber += 273.15 ;
      else if ( UnitLine->Type == U_T_F )
         InNumber = (( InNumber - 32.0 ) * 5 / 9 ) + 273.15 ;
      else if ( UnitLine->Type == U_T_R )
         InNumber = InNumber * 5 / 9 ;
   }
   else
      Multiplier = UnitLine->Conv ;

   if (( UnitLine = GetUnitLine ( UnitType, OutUnit )) ==
         (struct Units *) NULL )
             return  ( 0 ) ;

   if ( UnitType == UNITS_TEMP )
   {
      if ( UnitLine->Type == U_T_C )
         InNumber -= 273.15 ;
      else if ( UnitLine->Type == U_T_F )
         InNumber = (( InNumber - 273.15 ) * 1.80 ) + 32.0 ;
      else if ( UnitLine->Type == U_T_R )
         InNumber = InNumber * 1.80 ;
   }
   else
   {
      if ( UnitLine->Conv == 0.00 )
         return ( 0 );
      else
         Multiplier /= UnitLine->Conv ;

      InNumber *= Multiplier ;
   }

   return ( InNumber ) ;

}
/* -------------------------------------------------------------- */
int GetUnitElem ( InUnit, Unittab, NumUnits )
/* -------------------------------------------------------------- */
   char     * InUnit ;
   struct     Units * Unittab ;
   int        NumUnits ;
/* -------------------------------------------------------------- */
{
   int i ;
   int lth ;

   char Work [ MAXUNITLEN + 1 ] ;

   strncpy ( Work, InUnit, MAXUNITLEN ) ;

   ToLower ( Work ) ;

   if (( lth = strlen ( Work )) == 0 )
      return ( 0 ) ;

   for ( i = 1 ; i < NumUnits ; i ++ )
      if ( strncmp ((char *) Unittab [i].Tag, Work, lth ) == 0 )
         return ( i ) ;

   return ( 0 ) ;
}

/* -------------------------------------------------------------- */
double ConvDUnit ( InType, InNumber, InUnit )
/* -------------------------------------------------------------- */
   int      InType ;
   double   InNumber ;
   char    *InUnit ;
/* -------------------------------------------------------------- */
{

   int      UnitElem ;

   double   Multiplier ;

   if ( InType == U_NONE )
      return ( InNumber ) ;

   if ( InType == UNITS_TEMP )
   {
      UnitElem = GetUnitElem ( InUnit, & TempUnit, NUM_TEMPUNITS ) ;

      if ( UnitElem == U_NONE )
         return ( InNumber ) ;
      else if ( TempUnit [UnitElem].Type == U_T_KELVIN )
         return ( InNumber ) ;
      else if ( TempUnit [UnitElem].Type == U_T_C )
         return ( InNumber + 273.15 ) ;
      else if ( TempUnit [UnitElem].Type == U_T_F )
         return ((( InNumber - 32.0 ) * 5 / 9 ) + 273.15 ) ;
      else if ( TempUnit [UnitElem].Type == U_T_R )
         return ( InNumber * 5 / 9 ) ;
   }
   else
   {
      if ( InType == UNITS_MASS )
      {
         UnitElem = GetUnitElem ( InUnit, & MassUnit, NUM_MASSUNITS ) ;
         Multiplier = MassUnit [UnitElem].Conv ;
      }
      else if ( InType == UNITS_LENGTH )
      {
         UnitElem = GetUnitElem ( InUnit, & LenUnit, NUM_LENUNITS ) ;
         Multiplier = LenUnit [UnitElem].Conv ;
      }
      else if ( InType == UNITS_TIME )
      {
         UnitElem = GetUnitElem ( InUnit, & TimeUnit, NUM_TIMEUNITS ) ;
         Multiplier = TimeUnit [UnitElem].Conv ;
      }
      else if ( InType == UNITS_PRESS )
      {
         UnitElem = GetUnitElem ( InUnit, & PressUnit, NUM_PRESSUNITS ) ;
         Multiplier = PressUnit [UnitElem].Conv ;
      }
      else if ( InType == UNITS_ANGLE )
      {
         UnitElem = GetUnitElem ( InUnit, & AngleUnit, NUM_ANGLEUNITS ) ;
         Multiplier = AngleUnit [UnitElem].Conv ;
      }
      else
      {
         Multiplier = 1.00 ;
      }

      return ( InNumber * Multiplier ) ;
   }
}
/* -------------------------------------------------------------- */
char * UnitLabel ( InType, InUnit )
/* -------------------------------------------------------------- */
   int      InType ;
   char    *InUnit ;
/* -------------------------------------------------------------- */
{

   int         UnitElem ;

   static char None [1] ;

   None [1] = '\0' ;

   if ( InType == UNITS_TEMP )
   {
      UnitElem = GetUnitElem ( InUnit, & TempUnit, NUM_TEMPUNITS ) ;
      return (( char * ) TempUnit [UnitElem].Sym ) ;
   }
   else if ( InType == UNITS_MASS )
   {
      UnitElem = GetUnitElem ( InUnit, & MassUnit, NUM_MASSUNITS ) ;
      return (( char * ) MassUnit [UnitElem].Sym ) ;
   }
   else if ( InType == UNITS_LENGTH )
   {
      UnitElem = GetUnitElem ( InUnit, & LenUnit, NUM_LENUNITS ) ;
      return (( char * ) LenUnit [UnitElem].Sym ) ;
   }
   else if ( InType == UNITS_TIME )
   {
      UnitElem = GetUnitElem ( InUnit, & TimeUnit, NUM_TIMEUNITS ) ;
      return (( char * ) TimeUnit [UnitElem].Sym ) ;
   }
   else if ( InType == UNITS_PRESS )
   {
      UnitElem = GetUnitElem ( InUnit, & PressUnit, NUM_PRESSUNITS ) ;
      return (( char * ) PressUnit [UnitElem].Sym ) ;
   }
   else if ( InType == UNITS_ANGLE )
   {
      UnitElem = GetUnitElem ( InUnit, & AngleUnit, NUM_ANGLEUNITS ) ;
      return (( char * ) AngleUnit [UnitElem].Sym ) ;
   }
   else
   {
      return (( char * ) None ) ;
   }
}
