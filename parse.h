#ifndef PARSE_H

#define PARSE_H

#define COMMENTCHAR '#'

#ifdef PARSE_C

   int     Parse ( char *, char *, int, char ** ) ;
   int     isone ( char *, char ) ;
   char  * Trim ( char * ) ;
   void    ToLower ( char * ) ;

#else

   extern int     Parse ( char *, char *, int, char ** ) ;
   extern int     isone ( char *, char ) ;
   extern char  * Trim ( char * ) ;
   extern void    ToLower ( char * ) ;

#endif
#endif
