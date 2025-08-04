#define PATHPROC_C

#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#ifdef UNIX
#include <unistd.h>
#endif

#ifdef MSDOS
#include <io.h>               /* DOS needs stack >= 4096 */
#define access _access
#define R_OK    4
#endif

#include "parse.h"
#include "pathproc.h"

/* ------------------------------------------------------------------------ */
int PathProc ( BufLen, Targ, Path, What )
/* ------------------------------------------------------------------------ */
    size_t BufLen ;
    char * Targ ;
    char * Path ;
    char * What ;
/* ------------------------------------------------------------------------ */
{

   /* This li'l fun() looks for What in a PATHSEP sep'd PATH list  */
   /* returns the first fqpn of What or (char *) NULL if not found */
   /* example Path: /bin:/lib:/rocket/lib ( unix PATHSEP )         */
   /*         Path: \bin;\lib;\rocket\lib ( DOS PATHSEP )          */
   /* (somebody gotta help me with VMS)                            */
   /*                                                              */
   /* order counts !                                               */

   char *   DupePtr = (char *) NULL ;
   char *   TempPtr = (char *) NULL ;
   char *    DirPtr = (char *) NULL ;

   /* gotta dupe cause strtok boogers the original string */

   if (( DupePtr = strdup ( Path )) == (char *) NULL )
      return ( 0 ) ;                          /* needs errcode */

   TempPtr = DupePtr ;

   while (( DirPtr = strtok ( TempPtr, PATHSEP )) != (char *) NULL )
   {
      (void) FixPath ( BufLen, Targ, DirPtr, What ) ;

      if ( access ( Targ, R_OK ) == 0 )
      {
         free ( DupePtr ) ;
         return ( 1 ) ;
      }

      TempPtr = (char *) NULL ;     /* next call --> continues */
   }

   if ( DupePtr != (char *) NULL )
      free ( DupePtr ) ;

   return ( 0 ) ;
}
/* ------------------------------------------------------------------------ */
int WhereIs ( BufLen, Targ, What, EnvV, Dad )
/* ------------------------------------------------------------------------ */
    size_t BufLen ;
    char * Targ ;
    char * What ;
    char * EnvV ;
    char * Dad  ;
/* ------------------------------------------------------------------------ */
{

   /* notes:  User supplies pointer to Target Buffer
    * ( use PATH_MAX + NAME_MAX + 2  from <sys/limits.h> ??? )
    *
    * search algorithm:
    *
    *    0. Look in `pwd` v4.2
    *          return (1) if found
    *    1. ( EnvV != NULL ) --> try to access What in EnvV PATH
    *          return (1) if found
    *    2. look for a fqpn in Dad, try to access What in Dad's PATH
    *          return (1) if found
    *    3. get the PATH from getenv
    *       clone PATH
    *       for each Dir in PATH:
    *          try to access What in each PATH Dir
    *             return (1) if found
    *    4. return (0) if not found
    *
    *    *** check your return code -- Targ may have trash ! ***
    */

   int    i = 0 ;
   char * p ;

   char * PathPtr = (char *) NULL ;
   char * DirPtr  = (char *) NULL ;

   char   WorkBuf [ PATH_MAX + NAME_MAX + 2 ] ;

   /* 0. Try for What in `pwd` */
   if ( PathProc ( BufLen, Targ, ".", What ))
      return ( 1 ) ;

   /* 1. Try for What in EnvV */

   if ( EnvV != (char *) NULL )
      if ( PathProc ( BufLen, Targ, EnvV, What ))
         return ( 1 ) ;

   /* 2. look for a fqpn in Dad.  Try for What in there */
   /*    ( allows the user to spec a fqpn program )     */

   if (( Dad != (char *) NULL ) &&
      (( p = strrchr ( Dad, DIRSEP )) != (char *) NULL ))
   {
      PathPtr = Dad ;

      while ( PathPtr < p )
      {
         WorkBuf [i++] = * PathPtr ;
         PathPtr ++ ;
      }

      WorkBuf [i] = '\0' ;

      /* v4.1a passing WorkBuf directly caused coredump in SunOS */

      PathPtr = WorkBuf ;

      (void) FixPath ( BufLen, Targ, PathPtr, What ) ;

      if ( access ( Targ, R_OK ) == 0 )
         return ( 1 ) ;

   }

   /* 3. look for What in the PATH ( if PATH NULL, try for "." ) */

   if (( PathPtr = getenv ( "PATH" )) == (char *) NULL )
   {
      strcpy ( WorkBuf, "." ) ;
   }

   PathPtr = WorkBuf ;

   return ( PathProc ( BufLen, Targ, PathPtr, What )) ;

}
/* ------------------------------------------------------------------------ */
char * FixPath ( BufLen, Targ, Path, File )
/* ------------------------------------------------------------------------ */
    size_t BufLen ;
    char * Targ ;
    char * Path ;
    char * File ;
/* ------------------------------------------------------------------------ */
{
   int   l ;

   l = strlen ( Path ) - 1 ;

   if ( l < 0 )
   {
      (void) snprintf ( Targ, BufLen, "%s", File ) ;
   }
   else if ( Path [l] == DIRSEP )
   {
      (void) snprintf ( Targ, BufLen, "%s%s", Path, File ) ;
   }
   else
   {
      (void) snprintf ( Targ, BufLen, "%s%c%s", Path, DIRSEP, File ) ;
   }

   return ( Targ ) ;
}

/* ------------------------------------------------------------------------ */
char * DirName ( Targ, File )
/* ------------------------------------------------------------------------ */
    char * Targ ;
    char * File ;
/* ------------------------------------------------------------------------ */
{
   /* User sends Targ -- make it as long as File ! */

   int    i = 0 ;
   char * p = (char *) NULL ;
   char * q = (char *) NULL ;

   if (( q = strrchr ( File, DIRSEP )) == (char *) NULL )
      Targ [0] = '\0' ;
   else
   {
      p = File ;

      while ( p < q )
      {
         Targ [i++] = * p ;
         p ++ ;
      }
      Targ [i] = '\0' ;
   }

   return ( Targ ) ;
}

/* ------------------------------------------------------------------------ */
char * BaseName ( BufLen, Targ, File )
/* ------------------------------------------------------------------------ */
    size_t BufLen ;
    char * Targ ;
    char * File ;
/* ------------------------------------------------------------------------ */
{
   /* User sends Targ -- make it at least as long as File ! */

   int    i = 0 ;
   char * p = (char *) NULL ;
   char * q = (char *) NULL ;

   if (( q = strrchr ( File, DIRSEP )) == (char *) NULL )
      strncpy ( Targ, File, BufLen-1 ) ;
   else
   {
      if (( File + strlen ( File ) - 1 ) == q )     /* dupe unix behaviour */
      {
         if ( q == File )
            Targ [0] = '\0' ;
         else
         {
            while ( --p >= File )
               if ( *p == DIRSEP )
                  break ;

            i = 0 ;

            while ( ++p < q )
            {
               Targ [i++] = * p ;
            }

            Targ [i] = '\0' ;
         }
      }
      else
      {
         strncpy ( Targ, ++q, BufLen-1 ) ;
      }
   }

   return ( Targ ) ;
}

#ifdef MAIN

/* ------------------------------------------------------------------------ */
int main ( argc, argv )
/* ------------------------------------------------------------------------ */
  int      argc;
  char   * argv [];
/* ------------------------------------------------------------------------ */
{

   char * RaspPtr ;
   char   NullPtr = '\0' ;

   char   PathBuf [ PATH_MAX + 1 ] ;
   char   NameBuf [ NAME_MAX + 1 ] ;
   char   WorkBuf [ PATH_MAX + NAME_MAX + 2 ] ;

   RaspPtr = getenv ( "RASPHOME" ) ;

   printf ( "argv [0] = %s\n", argv [0] );

   if ( WhereIs ( WorkBuf, "pathproc",  RaspPtr, argv [0] ))
   {
      printf ( "fqpn     = %s\n", WorkBuf ) ;
      printf ( "Home Dir = %s\n", DirName ( PathBuf, WorkBuf )) ;
      printf ( "FileName = %s\n", BaseName ( PATH_MAX+NAME_MAX+1, 
                                             NameBuf, WorkBuf )) ;
   }
   else
      printf ( "fqpn     = %s\n", "not found!" ) ;

   return ( 0 ) ;

}

#endif
