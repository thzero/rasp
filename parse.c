#define PARSE_C

#include <stdio.h>
#include <ctype.h>
#include <string.h>

#include "parse.h"

/* ------------------------------------------------------------------------ */
int Parse ( line, delim, maxarg, word )
/* ------------------------------------------------------------------------ */
   char  *line;
   char  *delim;
   int   maxarg;
   char  *word [];
/* ------------------------------------------------------------------------ */
{
  int   i = 0;
  char  *j = line + strlen (line);

  while (( line < j ) && ( i < maxarg ))
  {
     while (( line < j ) && ( isone ( delim, *line ) == 1 ))
        line++ ;

     if (( line >= j ) || ( *line == COMMENTCHAR ))
        break;

     word [i++] = line;

     while (( line < j ) && ( isone ( delim, *line ) == 0 ))
        line++ ;

     if ( line >= j )
        break;

     *line++ = '\0';
  }

  return i;

}
/* ------------------------------------------------------------------------ */
int isone ( set, chr )
/* ------------------------------------------------------------------------ */
  char  *set ;
  char   chr ;
/* ------------------------------------------------------------------------ */
{
   char * l = set + strlen ( set ) ;

   while ( set < l )
      if ( chr == * set )
         return ( 1 );
      else
         set ++ ;

   return ( 0 );
}
/* ------------------------------------------------------------------------ */
char * Trim ( InStr )
/* ------------------------------------------------------------------------ */
   char * InStr ;
/* ------------------------------------------------------------------------ */
{
   int i, j, l, p;

   l = strlen ( InStr ) - 1;

   if ( InStr [ l ] == '\n' )
      InStr [ l-- ] = '\0' ;

   if ( l >= 0 )
   {
      for ( i = l ; i >= 0 ; i -- )          /* Scan back - to - front */
         if ( InStr [ i ] != ' ' )
            break ;

      l = i ;

      InStr [ ++i ] = '\0' ;

      if ( l > 0 )
      {
         for ( i = 0 ; i <= l ; i ++ )       /* Scan front - to - back  */
            if ( InStr [ i ] != ' ' )
               break ;

         if (( i > 0 ) && ( i < l ))
         {
            p = i-1 ;
            j = 0 ;
            for ( i = p ; i <= l ; i++ )
               InStr [ j ] = InStr [ i ];
         }
      }
   }
   return ( InStr );
}
/* ------------------------------------------------------------------------ */
void  ToLower ( InStr )
/* ------------------------------------------------------------------------ */
      char * InStr ;
/* ------------------------------------------------------------------------ */
{
   int   i = 0 ;

   while ( i < strlen ( InStr ))
   {
      if ( isupper ( InStr [ i ] ))
         InStr [ i ]  = tolower ( InStr [ i ] ) ;

      i ++ ;
   }

   return ;

}
