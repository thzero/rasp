#ifndef PATHPROC_H

#define PATHPROC_H

#ifndef DIRSEP
#ifdef UNIX
#define DIRSEP '/'
#endif

#ifdef MSDOS
#define DIRSEP '\\'
#endif
#endif

#ifdef UNIX
#define PATHSEP ":"
#endif

#ifdef MSDOS
#define PATHSEP ";"
#endif

#ifndef PATH_MAX
#define PATH_MAX 1025
#endif

#ifndef NAME_MAX
#define NAME_MAX 1025
#endif

/* v4.2 added size_t Buffer Length to PathProc, WhereIs, FixPath and BaseName */

#ifdef PATHPROC_C
   int      PathProc ( size_t, char *, char *, char *  ) ;
   int      WhereIs  ( size_t, char *, char *, char *, char * ) ;
   char *   FixPath  ( size_t, char *, char *, char *  ) ;
   char *   DirName  ( char *, char *  ) ;
   char *  BaseName  ( size_t, char *, char *  ) ;
#else
   extern int      PathProc ( size_t, char *, char *, char *  ) ;
   extern int      WhereIs  ( size_t, char *, char *, char *, char * ) ;
   extern char *   FixPath  ( size_t, char *, char *, char *  ) ;
   extern char *   DirName  ( char *, char *  ) ;
   extern char *  BaseName  ( size_t, char *, char *  ) ;
#endif
#endif
