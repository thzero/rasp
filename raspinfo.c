#include <stdio.h>
#include <ctype.h>
#include <string.h>
#include <math.h>          /* v-4.0b for extern double ceil () */

#define TRUE      1
#define FALSE     0
#define MAXENG    3
#define MAXT      256

FILE *efile, *fopen();

char efile_name[257] = {"rasp.eng"}; /* name of engine database file */

#define LPP 56

int Pages = 0 ;
int Lines = LPP ;

int DoPages = 1 ;
int DoCSV = 0 ;

struct engine {
    double t2;         /* thrust duration    (seconds)                 */
    double m2;         /* propellant wt.     (kilograms)               */
    double wt;         /* initial engine wt. (kilograms)               */
    double thrust[MAXT]; /* thrust curve     (Time-sec,Thrust-Newtons) */
    double navg;       /* average thrust     (newtons)                 */
    double ntot;       /* total impulse      (newton-seconds)          */
    double npeak;      /* peak thrust        (newtons)                 */
    int   dia;         /* engine diameter    (millimeters)             */
    int   len;         /* engine length      (millimeters)             */
    int   delay[8];    /* ejection delays available (sec)              */
    char  mfg[32];     /* manufacturer info                            */
    char  code[32] ;   /* engine name                                  */
       };

struct engine e_info[MAXENG];

load_engine(e) int e; {
  int t, dia, len, more;
  char s[256], *c, sdelay[32];
  double sum,peak, t1, t2, f1, f2;
  double *p;

   double ddiam, dlen ;

  for(more = TRUE; more;) {
    if((c = fgets(s, 256, efile)) != NULL) {
      if(*c != ';') {

        /* undosify */

        if (( c = strrchr ( s, '\r' )) != (char *) NULL )
           *c = '\0' ;

        if ( sscanf ( s, "%s %lf %lf %s %lf %lf %s",
                        e_info[e].code,
                        /* &e_info[e].dia, &e_info[e].len, */
                        &ddiam, &dlen,
                        sdelay,
                        &e_info[e].m2,  &e_info[e].wt,
                        e_info[e].mfg ) != 7 )
        {
          printf("\n*** Error - Bad line in rasp.eng\n*** [%s]\n", s);

          printf ( "    Motor Code:  %s\n", e_info[e].code ) ;
       /* printf ( "    Diameter:    %d\n", e_info[e].dia  ) ;
          printf ( "    Length:      %d\n", e_info[e].len  ) ; */
          printf ( "    Diameter:    %lf\n", ddiam  ) ;
          printf ( "    Length:      %lf\n", dlen  ) ;
          printf ( "    Delays:      %s\n", sdelay ) ;
          printf ( "    ProMass:     %lf\n", e_info[e].m2 ) ;
          printf ( "    MotMass:     %lf\n", e_info[e].wt ) ;
          printf ( "    Mfg Notes:   %s\n", e_info[e].mfg ) ;

          return( 0 );
        }

        /* too hard to change e_info ... round up to even mm */

        e_info[e].dia = (int) ceil ( ddiam ) ;
        e_info[e].len = (int) ceil ( dlen ) ;

        more = FALSE;

      }
    }
    else
      return(-1);
  }
  t = 0;
  for(more = TRUE; more;) {
    if((c = fgets(s, 256, efile)) != NULL) {
      if(*c != ';') {
        if(t >= MAXT) {
          printf("\n*** Error - Thrust table overflow in rasp.eng\n");
          return( 1 ) ;     // exit();
        }
        if(sscanf(s, "%lf %lf",
                  &e_info[e].thrust[t], &e_info[e].thrust[t+1]) != 2) {
          printf("\n*** Error - Bad thrust table line in rasp.eng\n");
          return( 1 ) ;     // exit();
        }
        if (( e_info[e].thrust[t] > 0 ) && ( e_info[e].thrust[t+1] == 0 ))
        {
          e_info[e].t2 = e_info[e].thrust[t];
          more = FALSE;
        }
        else
          t += 2;
      }
    }
    else {
      printf("\n*** Error - unexpected EOF while loading thrust curve.\n");
      return( 1 ) ;     // exit();
    }
  }
  t1 = f1 = sum = peak = 0.0;
  p = &e_info[e].thrust[0];
  do {
    t2 = *p++;
    f2 = *p++;
    if(f2 > peak) peak = f2;
    sum += (t2 - t1) * (f1 + f2) * 0.5;
    t1 = t2;
    f1 = f2;
  } while (( f1 != 0.0 ) || ( t1 == 0.0 ));

  e_info[e].ntot = sum;
  e_info[e].npeak = peak;
  e_info[e].navg = sum / t1;
  c = sdelay;
  for(t = 0; t < 7; t++) {
    e_info[e].delay[t] = (int) strtol(c, &c, 10);
    if(*c != '-') {
      e_info[e].delay[t+1] = -1;
      break;
    }
    else
      c++;

  }
  return( e );  // exit( e );
}

print_engine_info(e)
     int e;
{
  int d;

  char Avg [ 8 ] ;

  char Tot [ 8 ] ;

  char Max [ 8 ] ;

  char MM  [ 8 ] ;

  char PM  [ 8 ] ;

  char Mfg [ 6 ] ;

  strncpy ( Mfg, e_info[e].mfg, 5 ) ;

  Mfg [5] = '\0' ;

  if ( e_info[e].wt >= 100.0 )
     sprintf ( MM, "%6.2lf", e_info[e].wt );
  else if ( e_info[e].wt >= 10.0 )
     sprintf ( MM, "%6.3lf", e_info[e].wt );
  else if ( e_info[e].wt >= 1.0 )
     sprintf ( MM, "%6.4lf", e_info[e].wt );
  else
     sprintf ( MM, "%6.4lf", e_info[e].wt );

  if ( e_info[e].m2 >= 100.0 )
     sprintf ( PM, "%6.2lf", e_info[e].m2 );
  else if ( e_info[e].m2 >= 10.0 )
     sprintf ( PM, "%6.3lf", e_info[e].m2 );
  else if ( e_info[e].m2 >= 1.0 )
     sprintf ( PM, "%6.4lf", e_info[e].m2 );
  else
     sprintf ( PM, "%6.4lf", e_info[e].m2 );

  if ( e_info[e].navg >= 1000 )
     sprintf ( Avg, "%6.0lf", e_info[e].navg );
  else if ( e_info[e].navg >= 100 )
     sprintf ( Avg, "%6.1lf", e_info[e].navg );
  else if ( e_info[e].navg >= 10 )
     sprintf ( Avg, "%6.2lf", e_info[e].navg );
  else 
     sprintf ( Avg, "%6.3lf", e_info[e].navg );

  if ( e_info[e].ntot >= 1000 )
     sprintf ( Tot, "%6.0lf", e_info[e].ntot );
  else if ( e_info[e].ntot >= 100 )
     sprintf ( Tot, "%6.1lf", e_info[e].ntot );
  else if ( e_info[e].ntot >= 10 )
     sprintf ( Tot, "%6.2lf", e_info[e].ntot );
  else 
     sprintf ( Tot, "%6.3lf", e_info[e].ntot );

  if ( e_info[e].npeak >= 1000 )
     sprintf ( Max, "%6.0lf", e_info[e].npeak );
  else if ( e_info[e].npeak >= 100 )
     sprintf ( Max, "%6.1lf", e_info[e].npeak );
  else if ( e_info[e].npeak >= 10 )
     sprintf ( Max, "%6.2lf", e_info[e].npeak );
  else 
     sprintf ( Max, "%6.3lf", e_info[e].npeak );

   if ( DoCSV )
   {
  printf("\"%s\",\"%s\",%s,%s,%.2lf,%s,%s,%s,\"%dx%d\"",
             e_info[e].code, Mfg,
             Tot, Avg, 
             e_info[e].t2,
             Max, MM, PM,
             e_info[e].dia, e_info[e].len ) ;

      for(d = 0; e_info[e].delay[d] >= 0; d++)
        if ( d == 0 )
          printf(",\"%d", e_info[e].delay[d]);
        else
          printf("-%d", e_info[e].delay[d]);

      printf("\"\n");
   }
   else
   {
      printf("%-9s %-5s  %6s %6s %5.2lf  %6s  %6s  %6s %dx%d",
             e_info[e].code, Mfg,
             Tot, Avg, 
             e_info[e].t2,
             Max, MM, PM,
             e_info[e].dia, e_info[e].len ) ;

      for(d = 0; e_info[e].delay[d] >= 0; d++)
        if ( d == 0 )
          printf(" %d", e_info[e].delay[d]);
        else
          printf("-%d", e_info[e].delay[d]);

      printf("\n");
   }
}

int print_engine_header( ) 
{

   int L = 4 ;  /* set to header line count */

   if ( Pages++ > 0 )
   {
      if ( DoPages == 0 ) 
         return ( L ) ;
      else
         printf ( "\f\n" ) ;
   }

   if ( DoCSV )
   {
      printf("\"%s\",\"%s\",\"%s\",\"%s\",\"%s\",\"%s\",\"%s\",\"%s\",\"%s\"\n",
             "", "", 
             "Total", "Avg", 
             "Burn", 
             "Peak", "Motor", "Pro",
             "\",\"" ) ;
    
      printf("\"%s\",\"%s\",\"%s\",\"%s\",\"%s\",\"%s\",\"%s\",\"%s\",\"%s\"\n",
             "Motor", "Motor", 
             "Impulse", "Thrust", 
             "Time", 
             "Thrust", "Mass", "Mass",
             "\",\"" ) ;
    
      printf("\"%s\",\"%s\",\"%s\",\"%s\",\"%s\",\"%s\",\"%s\",\"%s\",\"%s\"\n",
             "Desig", "Mfg", 
             "(Nsec)", "(N)", 
             "(sec)", 
             "(N)", "(Kg)", "(Kg)",
             "D x L\",\"Delays" ) ;
   }
   else
   {
      printf("%-9s %-5s  %6s %6s %5s  %6s  %6s  %6s %s %d\n",
             "", "", 
             "Total", "Avg", 
             "Burn", 
             "Peak", "Motor", "Pro",
             "       Page ", Pages ) ;
    
      printf("%-9s %-5s %7s %6s %5s  %6s  %6s  %6s %s\n",
             " Motor", "Motor", 
             "Impulse", "Thrust", 
             "Time", 
             "Thrust", "Mass", "Mass",
             "" ) ;
    
      printf("%-9s %-5s  %6s %6s %5s  %6s  %6s  %6s %s\n",
             " Desig", "Mfg", 
             "(Nsec)", "(N)", 
             "(sec)", 
             "(N)", "(Kg)", "(Kg)",
             "D x L  Delays" ) ;
    
      printf("%-9s %-5s %7s %6s %5s  %6s  %6s  %6s %s\n",
             "=========", "=====", 
             "=======", "======", 
             "=====", 
             "======", "======", "======",
             "=================" );
   }
    return ( L ) ;
}

/*************************************************************************/
void DoIt ()
/*************************************************************************/
{

   if (( efile = fopen ( efile_name, "r" )) == NULL) 
   {
      fprintf ( stderr, "\n*** Error - unable to open engine database %s ***\n",
                efile_name );
      return ;
   }

   if ( DoCSV )
      Lines = print_engine_header( );
      
   while ( load_engine ( 0 ) != -1 )
   {
      if (( DoCSV == 0 ) && ( ++ Lines > LPP ))
         Lines = print_engine_header( );

      print_engine_info ( 0 ) ;
      
   }
}
/*************************************************************************/
main ( argc, argv )
int    argc;
char * argv[];
/*************************************************************************/
{

   int argp = 1 ;

   if ( argc > argp )
   {
      if ( * argv [argp] == '-' )
      {
         if (( * ++ argv [argp] == 'q' ) || ( * argv [argp] == 'Q' ) ||
             (    * argv [argp] == 's' ) || ( * argv [argp] == 'S' ))
         {
            DoPages = 0 ;
         }
         else if (( * argv [argp] == 'c' ) || ( * argv [argp] == 'C' ))
         {
            DoCSV = 1 ;
            DoPages = 0 ;
         }

         argp ++ ;
      }
   }

   if ( argc > argp )
   {
      while ( argc > argp )
      {
         strncpy ( efile_name, argv [ argp ], 256 ) ;

         DoIt () ;
         argp ++ ;
      }
   }
   else
   {
      DoIt () ;
   }

   return( 0 );  // exit ; 
}
