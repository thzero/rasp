/*
 * RASP89 - Rocket Altitude Simulation Program
 * Based on the simple BASIC program written by
 * Harry Stine in 1979, modified and converted
 * into C by Mark A. Storin, Sept/Oct 1989.
 * Rev 2 by Kent Hoult, June 1990.
 *
 * 10-20-89 modified to allow multiple stages up to 3.
 * 07-01-90 modified to use linear segment engine thrust tables from data file
 *          smaller time increments, and crude supersonic transition drag.
 * 6/7/93   Modified to support staging delays.
 *          Made changes to the supersonic transition drag equations.
 *          Migrated lots of global variables to local (with meaninful names)
 *          Rev #3  Stu Barrett
 * 12/29/93 Added support for VAX/VMS - Rusty Whitman
 * 02/15/94 Decrease air density with altitude/temp - added air_density()
 *          Make output gnuplot compatible
 *          Rev 3.2  - Mark C. Spiegl (spiegl@rtsg.mot.com)
 * 06-15-95 Changed Data Entry Routines to default to previous values
 *          Added entry from batch file ( see vul.ovi )
 *          Added Usr Defined Coast Time Past Apogee
 *          Added Barometric Pressure --> Rho0 = f ( T, P ) Calc
 *          Added Launch Pad Elevation
 *          Added Fin Number, Thickness & Span to compute Effective
 *             Cross Sectional Area
 *          Added cd to stage structure
 *          Changed air_density() data table, added interpolation between
 *             table entries and now pass launch pad elevation.
 *          Consume propellant mass as a fraction of Impulse / Total Impulse
 *          Added M,C&B Drag Divergence Calc.
 *
 *             Sharp Noses:
 *                   /
 *                  |                                 2
 *                  | Cd0 * ( 1.0 + 35.5 * ( M - 0.9 ) )   ( 0.9 <= M <= 1.05 )
 *             Cd = |
 *                  |        /               -5.2 * ( M - 1.05 )\
 *                  | Cd0 * |( 1.27 + 0.53 * e                   | ( M > 1.05 )
 *                  |        \                                  /
 *                   \
 *
 *             Round Noses:
 *                   /
 *                  |                                 1.1
 *                  | Cd0 * ( 1.0 + 4.88 * ( M - 0.9 ) )   ( 0.9 <= M <= 1.2 )
 *             Cd = |
 *                  |        /              -5.75 * ( M - 1.2 ) \
 *                  | Cd0 * |( 2.0 + 0.30 * e                    | ( M > 1.2 )
 *                  |        \                                  /
 *                   \
 *
 *          Added Nose Type ( O,C,E,P,B,X ) to Input For The Above
 *          Changed Drag Output to display Drag in Newtons
 *          Changed displayed Mass to Grams
 *          Cleaned up output
 *          Fixed divide by zero error for boosted dart
 *          Made rasp.h, n.h. units.h and parse.h
 *          Rev 4.0  - Konrad J. Hambrick (konrad@netcom.com, konrad@ys.com)
 *
 * 08-30-98 Added Processing for RASPHOME env varb.  RASPHOME can include
 *          multiple paths delimited by the separator in the traditional
 *          PATH env varb.  ( i.e. unix == ':' ; DOS == ';' ; VMS == ????? )
 *          RASP looks for rasp.eng in:   1. Paths in RASPHOME
 *                                        2. In RASP's executable path
 *                                        3. In the paths of PATH itself.
 *          ( somebody please fix VMS ;-)
 *          ( added module pathproc.c and pathproc.h )
 *          Rev 4.1 -- Konrad J. Hambrick (konrad@netcom.com, konrad@ys.com)
 *
 * 10-21-98 Fixed redundant fclose() in n.c::ToDaMoonAlice()
 *          Thanks to Jeff Taylor
 *          Rev 4.1b -- Konrad J. Hambrick (konrad@netcom.com, konrad@ys.com)
 *
 * 04-22-00 Cleaned up possible buffer overflow candidates ( strcpy / sprintf )
 *          Fixed bug in PathProc () -- changed return type to int ( instead
 *          of char * ).  From time-to-time, gdb showed the target buffer was
 *          initialized to a NULL pointer :-(
 *          Changed functions in pathproc.c to require a target buffer length
 *          in order to eliminate buffer overflows.
 *          Rev 4.2 -- Konrad J. Hambrick (konrad@netcom.com konrad@kjh-com.com)
 */

#define RASP_C

#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include <math.h>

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
#include "units.h"
#include "rasp.h"
#include "n.h"

double ISAtemp () ;

/*************************************************************************/
print_engine_header()
/*************************************************************************/
{
   fprintf ( stream,"%c\n", ch1 );
   fprintf ( stream,"%c%-5s  %-7s  %8s  %8s  %8s  %6s  %s\n",
                     ch1,"","","Average","Total","Peak","Burn","" );
   fprintf ( stream,"%c%-5s  %-7s  %8s  %8s  %8s  %6s  %s\n",
                     ch1,"","","Thrust","Impulse","Thrust","Time","Delays","" );
   fprintf ( stream,"%c%-5s  %-7s  %8s  %8s  %8s  %6s  %s\n",
                     ch1,"Type","Mfg/Opt","(Nt) ","(Nt-Sec)","(Nt) ","(Sec)","(Sec)" );
   fprintf ( stream,"%c%-5s  %-7s  %8s  %8s  %8s  %6s  %s\n",
                     ch1, "=====","=======","========","========","========","======","=========" );
}

/*************************************************************************/
print_engine_info(e)
   int e;
/*************************************************************************/
{
   int d;

   print_engine_header();

   fprintf ( stream,"%c%-5s  %-7s  %8.2f  %8.2f  %8.2f  %6.3f  ",
                     ch1,
                     e_info[e].code, e_info[e].mfg,
                     e_info[e].navg, e_info[e].ntot, e_info[e].npeak,
                     e_info[e].t2 );

   for(d = 0; e_info[e].delay[d] >= 0; d++ )
      fprintf ( stream, "%d ", e_info[e].delay[d] );

   fprintf ( stream,"\n");
}

/*************************************************************************/
load_engine(e)
      int e;
/*************************************************************************/
{
   int t, more, lth ;
   char s[257], *c, sdelay[32];
   double sum,peak, t1, t2, f1, f2;
   double *p;

   double ddiam, dlen ;

   for(more = TRUE; more;)
   {
      if((c = fgets(s, 256, efile)) != NULL)
      {
         if (*c != ';')
         {

            /* v4.0a -- UnDOSify the .eng file ... */
            /* wac trailing <cr>, <lf>, etc ... */

            lth  = strlen ( s )  - 1 ;

            while ( lth >= 0 )
            {
               if ( iscntrl ( s [ lth ] ))
                  s [ lth -- ] = '\0' ;
               else
                  break ;
            }

            /*
            if (( c = strrchr ( s, '\r' )) != (char *) NULL )
               *c = '\0' ;
             */

            if ( sscanf ( s, "%s %lf %lf %s %lf %lf %s",
                              e_info[e].code,
                              &ddiam, &dlen,
                              sdelay,
                              &e_info[e].m2,  &e_info[e].wt,
                              e_info[e].mfg ) != 7 )
            {
               fprintf ( stderr,
                         "\n*** Error - Bad line in rasp.eng\n*** [%s]\n", s);

               fprintf ( stderr, "    Motor Code:  %s\n", e_info[e].code ) ;
               fprintf ( stderr, "    Diameter:    %lf\n", ddiam  ) ;
               fprintf ( stderr, "    Length:      %lf\n", dlen  ) ;
               fprintf ( stderr, "    Delays:      %s\n", sdelay ) ;
               fprintf ( stderr, "    ProMass:     %lf\n", e_info[e].m2 ) ;
               fprintf ( stderr, "    MotMass:     %lf\n", e_info[e].wt ) ;
               fprintf ( stderr, "    Mfg Notes:   %s\n", e_info[e].mfg ) ;

               exit( 1 );
            }

            e_info[e].dia = (int) ceil ( ddiam ) ;
            e_info[e].len = (int) ceil ( dlen ) ;

            more = FALSE;
         }
      }
      else
         return(-1);
   }

   t = 0;

   for(more = TRUE; more;)
   {
      if((c = fgets(s, 256, efile)) != NULL)
      {
         if (*c != ';')
         {
            if(t >= MAXT)
            {
               fprintf ( stderr,
                         "\n*** Error - Thrust table overflow in rasp.eng\n");
               exit( 2 );
            }

            if ( sscanf ( s, "%lf %lf",   &e_info[e].thrust[t],
                                          &e_info[e].thrust[t+1]) != 2 )
            {
               fprintf ( stderr, "\n*** Bad thrust table line\n*** %s\n", s);
               exit( 2 );
            }

            /* v4.0a -- ignore 0.00, 0.00 thrust lines -- */

            if (( e_info[e].thrust[t] > 0.0 ) ||
                ( e_info[e].thrust[t+1] > 0.0 ))
            {
               if ( e_info[e].thrust[t+1] == 0 )
               {
                  e_info[e].t2 = e_info[e].thrust[t];    /* Thrust Duration */

                  more = FALSE;
               }
               else
               {
                  t += 2;
               }
            }
         }
      }
      else
      {
         fprintf ( stderr,
                   "\n*** Error - unexpected EOF while loading thrust curve.\n");
         exit( 3 );
      }
   }

   t1 = f1 = sum = peak = 0.0;

   p = &e_info[e].thrust[0];

   do
   {
      t2 = *p++;
      f2 = *p++;

      if ( f2 > peak )
         peak = f2;

      /* Trapezoid Rule */

      sum += (t2 - t1) * (f1 + f2) * 0.5;

      t1 = t2;
      f1 = f2;

   } while ( f1 != 0.0 ) ;

   e_info[e].ntot = sum;
   e_info[e].npeak = peak;

   /* kjh -- for the boosted dart thrust curve */

   if ( t1 != 0.00 )
      e_info[e].navg = sum / t1;
   else
      e_info[e].navg = 0;

   c = sdelay;

   for(t = 0; t < 7; t++)
   {
      e_info[e].delay[t] = (int) strtol(c, &c, 10);

      if(*c != '-')
      {
         e_info[e].delay[t+1] = -1;
         break;
      }
      else
         c++;
   }

   return(e);
}

/*************************************************************************/
int findmotor ( Name, e )
    char * Name ;
    int    e ;
/*************************************************************************/
{

   int RetCode = 0 ;

   int i ;

   for ( i = 0 ; i < strlen ( Name ); i++ )
       if ( islower ( Name [i] ))
          Name [i] = toupper ( Name [i] );

   if (( efile = fopen ( ename, "r" )) == NULL )
   {
      fprintf ( stderr,
                "\n*** Error - unable to open engine database %s ***\n",
                ename);

      return ( -1 ) ;
   }
   else
   {
      while ( load_engine ( e ) >= 0 )
      {
         if ( strcmp ( Mcode, e_info[e].code ) == 0 )
         {
            RetCode = 1 ;
            break ;
         }
      }
   }

   fclose ( efile ) ;

   return ( RetCode ) ;
}
/*************************************************************************/
int getmotor(st)
    int st;
/*************************************************************************/
{
   int   i, match, e;

   int   GotFile = 1 ;

   char  * Word [ 3 ] ;
   int   arg ;

   match = FALSE;

   e = nexteng++;

   do
   {
      /* kjh Changed it */

      /* v4.2 note -- these invocations of sprintf only process internally *
       *              controlled strings ( PROMPT's ).  No need to change  *
       *              calls to snprintf here kjh A00422                    */

      if (stagenum > 1)
         sprintf ( PROMPT, "Stage %d Motor Code ", st ) ;
      else
         sprintf ( PROMPT, "Motor Code " ) ;

      GetStr ( PROMPT, MLines [ st-1 ].MEnt, RASP_BUF_LEN );

      strncpy ( Mcode, MLines [ st-1 ].MEnt, RASP_BUF_LEN ) ;

      arg = Parse ( Mcode, DELIM, 3, Word ) ;

      if ( arg > 0 )
         ToLower ( Word [ 0 ] ) ;

      GotFile = 1 ;

      if (( arg >= 3 ) && ( strcmp ( Word [ 0 ], "file" ) == 0 ))
      {
         /* v4.1 strcpy ( ename, Word [ 1 ] ) ; */

         if ( access ( Word [1], R_OK ) == 0 )
         {
            strncpy ( ename, Word [ 1 ], RASP_FILE_LEN ) ;
         }
         else
            GotFile = WhereIs ( RASP_FILE_LEN, 
                                ename, Word [1], RaspHome, PrgName );

         strncpy ( Mcode, Word [ 2 ], RASP_BUF_LEN ) ;
      }
      else
         strncpy ( Mcode, Word [ 0 ], RASP_BUF_LEN ) ;

      if (( GotFile ) && ( findmotor ( & Mcode, e ) > 0 ))
         match = TRUE ;

   } while (match == FALSE);

   return (e);

  }

/*************************************************************************/
choices()
/*************************************************************************/
{
   int i;
   double wt;
   double stage_delay = 0;

   /* kjh Changed it */


   GetStr ( "Rocket Name", rname, RASP_BUF_LEN ) ;

   if ( strcmp ( rname, oname ) != 0 )
   {
      strncpy ( oname, rname, RASP_BUF_LEN );
      bname [ 0 ] = '\0' ;
   }

   stagenum = GetInt ( "Number of Stages", stagenum ) ;

   for (i = 0; i < stagenum; i++)
   {

      stages[i].engcnum = getmotor ( i + 1 );

      /* kjh Changed it */

      if (stagenum > 1)
          sprintf ( PROMPT, "Number of Engines in Stage %d", i+1 );
      else
          sprintf ( PROMPT,  "Number of engines" );

      stages[i].engnum = GetInt ( PROMPT, stages[i].engnum );

      /* kjh Added it */

      if ( i == 0 )
         Nose = GetNose ( "Nose ( <O>give,<C>onic,<E>lliptic,<P>arabolic,<B>lunt )", Nose );

      /* kjh Changed it */

      if (stagenum > 1)
         sprintf ( PROMPT, "Weight of Stage %d w/o Engine in Ounces", i+1 ) ;
      else
         sprintf ( PROMPT, "Weight of Rocket w/o Engine in Ounces" ) ;

      o_wt[i] = GetDbl ( PROMPT, o_wt[i] );

      stages[i].weight = o_wt[i] * OZ2KG;

      /* kjh Changed it */

      if (stagenum > 1)
          sprintf ( PROMPT, "Maximum Diameter of Stage %d in Inches", i + 1 );
      else
          sprintf ( PROMPT, "Maximum Body Diameter in Inches" ) ;

      stages[i].maxd = GetDbl ( PROMPT, stages[i].maxd );

      /* kjh Added it */

      if (stagenum > 1)
          sprintf ( PROMPT, "Number of Fins on Stage %d", i + 1 );
      else
          sprintf ( PROMPT, "Number of Fins" ) ;

      fins[i].num = GetInt ( PROMPT, fins[i].num );

      /* kjh Added it */

      if ( fins[i].num == 0 )
      {
         fins[i].thickness = 0.0;
         fins[i].span = 0.0 ;
      }
      else
      {
         if (stagenum > 1)
             sprintf ( PROMPT, "Max Thickness of Fins on Stage %d (Inches) ", i + 1 );
         else
             sprintf ( PROMPT, "Max Thickness of Fins (Inches) " ) ;

         fins[i].thickness = GetDbl ( PROMPT, fins[i].thickness );

         /* kjh Added it */

         if (stagenum > 1)
         {
             sprintf ( PROMPT, 
                       "Max Span of Fins on Stage %d (Inches -- From BT, Out) ",
                       i + 1 );
         }
         else
         {
             sprintf ( PROMPT, "Max Span of Fins (Inches -- From BT, Out) " ) ;
         }

         fins[i].span = GetDbl ( PROMPT, fins[i].span );
      }

      fins[i].area = fins[i].num * fins[i].thickness * fins[i].span
                                 * IN2M              * IN2M;

      /* kjh Added it */

      if (stagenum > 1)
      {
          sprintf ( PROMPT, 
                    "Drag Coefficient of Rocket From Stage %d, Up ", i + 1 );
      }
      else
      {
          sprintf ( PROMPT, "Drag Coefficient " ) ;
      }

      stages[i].cd = GetDbl ( PROMPT, stages[i].cd );

      if (i + 1 < stagenum)
      {

          /* kjh Changed it */

         sprintf ( PROMPT, "Staging Delay for Stage %d in Seconds", i + 2 ) ;
         stage_delay = GetDbl ( PROMPT, stage_delay ) ;
      }

      /* figure start and stop times for motor burn  and stage */

      if (i == 0)
         stages[i].start_burn = 0;
      else
         stages[i].start_burn = stages[i-1].end_stage;

      stages[i].end_burn = stages[i].start_burn + e_info[stages[i].engcnum].t2;
      stages[i].end_stage = stages[i].end_burn + stage_delay;

      /* figure weight for stage and total rocket */

      stages[i].totalw = stages[i].weight +
                         (e_info[stages[i].engcnum].wt * stages[i].engnum);

      rocketwt += stages[i].totalw;

   }

   /* Environmental Data */

   /* kjh added it */

   site_alt *= M2FT ;

   site_alt = GetDbl ("Launch Site Altitude in Feet", site_alt );

   site_alt /= M2FT ;

   /* kjh Changed it */

   faren_temp = GetDbl ("Air Temp in DegF", faren_temp );

   base_temp = (faren_temp - 32) * 5/9 + 273.15;  /* convert to degK */

   mach1_0 = sqrt ( MACH_CONST * base_temp ) ;

   /* kjh added it */

   baro_press = 1 - ( 0.00000688 * site_alt * M2FT ) ;
   baro_press =  STD_ATM * exp ( 5.256 * log ( baro_press )) ;

   baro_press  = GetDbl ("Barometric Pressure at Launch Site", baro_press );

   Rho_0 = ( baro_press * IN2PASCAL ) / ( GAS_CONST_AIR * base_temp ) ;

   /* kjh added it */

   Rod = Rod / IN2M ;
   Rod = GetDbl ("Launch Rod Length ( inch )", Rod ) ;
   Rod = Rod * IN2M ;

   /* kjh Changed it */

   coast_base = GetDbl ( "Coast Time (Enter 0.00 for Apogee)", coast_base );

   /* destnum = 1;        kjh changed this */

   do
   {

      /* kjh changed it */

      destnum = GetInt ( "Send Data to:\n\t(1) Screen\n\t(2) Printer\n\t(3) Disk file\nEnter #", destnum );

#ifdef MSDOS

      if ( destnum == 1 )
         strncpy ( fname, "CON", RASP_FILE_LEN );
      else if ( destnum == 2 )
         strncpy ( fname, "PRN", RASP_FILE_LEN );

#endif

#ifdef UNIX

      if ( destnum == 1 )
         strncpy ( fname, "/dev/tty", RASP_FILE_LEN ) ;
      else if ( destnum == 2 )
         strncpy ( fname, "/dev/lp", RASP_FILE_LEN );

#endif

#ifdef VMS

      if ( destnum == 1 )
         strncpy ( fname, "TT:", RASP_FILE_LEN );
      else if ( destnum == 2 )
         strncpy ( fname, "LP:", RASP_FILE_LEN );

#endif

      else
      {
         /* kjh added this */

         for ( i = 0 ; i < strlen ( Mcode ) ; i++ )
             if ( isupper ( Mcode[i] ))
                Mcode[i] = tolower ( Mcode[i] );

          if ( strlen ( bname ) == 0 )
            GetStr ( "Enter File Base Name", bname, RASP_BUF_LEN ) ;

          /* v4.2 user input here -- candidate for buffer overflow ... */
          snprintf ( fname, RASP_FILE_LEN, "%s.%s", bname, Mcode ) ;

          /* kjh changed this */

          GetStr ( "Enter File Name", fname ,RASP_BUF_LEN ) ;
      }

      if ((stream = fopen(fname,"w")) == NULL)
         fprintf ( stderr, "%s cannot be opened.\n",fname);

   } while (stream == NULL);

   wt = rocketwt;

   dumpheader ( wt ) ;
}

/* kjh moved this out of Choices () */
/*************************************************************************/
dumpheader( wt )
/*************************************************************************/
   double wt;
/*************************************************************************/
{
   int i;

   fprintf ( stream, "%c\n",ch1 );

   fprintf ( stream,"%cRocket Name:  %s\n", ch1, rname ) ;
   fprintf ( stream,"%cMotor File:   %s\n", ch1, ename ) ;

   for (i = 0; i < stagenum; i++)
   {
      fprintf ( stream, "%c\n",ch1 );

      fprintf ( stream,"%c%5s  %-16s  %8s  %8s  %8s  %9s\n",
         ch1,"Stage","Engine","Bare","Launch","AirFrame","Effective" );

      fprintf ( stream,"%c%5s  %-16s  %8s  %8s  %8s  %9s  %5s\n",
         ch1,"Num","(Qt) Type","Weight","Weight","Diameter","Diameter", "Cd" );

      fprintf ( stream,"%c%5s  %-16s  %8s  %8s  %8s  %9s  %5s\n",
         ch1,"=====","================","========","========","========","=========","=====" );

      fprintf(stream, "%c%5d  (%1d) %-12s  %8.2f  %8.2f  %8.3f  %9.3f  %5.3f\n",
         ch1, i + 1, stages[i].engnum, e_info[stages[i].engcnum].code,
         stages[i].weight / OZ2KG, wt / OZ2KG, stages[i].maxd,
            (stages[i].maxd + ( sqrt (    fins[i].area /
                                        ( IN2M*IN2M*M_PI )) / 2 )),
             stages[i].cd );

     wt -= stages[i].totalw;

     print_engine_info(stages[i].engcnum);

   }

   if (verbose)
   {
     fprintf(stream, "%c\n%c%4s %10s %10s %10s %11s %10s %10s\n", ch1, ch1,
             "Time", "Altitude", "Velocity","Accel", "Weight", "Thrust", "Drag");
     fprintf(stream, "%c%4s %10s %10s %10s %11s %10s %10s\n", ch1,
             "(Sec)", "(Feet)", "(Feet/Sec)", "(Ft/Sec^2)", "(Grams)", "(Newtons)" , "(Newtons)");
     fprintf(stream, "%c%4s %10s %10s %10s %11s %10s %10s\n", ch1,
             "-----", "---------", "---------", "---------", "-----------", "---------", "---------");
   }
/* else
      fprintf ( stream, "%c\n", ch1 );
 */
}
/*************************************************************************/
calc()
/*************************************************************************/
{

   double floor();
   int j;                                   /* iteration variable */
   int thrust_index = 0;                    /* index into engine table */
   int stage_engcnum,                       /* engcnum for current stage */
       this_stage = 0;                      /* current stage */
   double stage_time = 0.0,                 /* elapsed time for current stage */
          burn_time = 0.0,                  /* Elapsed time for motor burn */
          stage_wt,                         /* current wt of this_stage */
          stage_diam;                       /* max diam at current time */
   double t_rod = 0.0, v_rod  ;             /* launch rod info */
   double c;
   double cc, drag_bias;
   double thrust = 0.0;                     /* Thrust */
   double vel = 0.0;                        /* Velocity */
   double accel = 0.0;                      /* Acceleration */
   double alt = LAUNCHALT ;                 /* Altitude */
   double print_vel, print_alt, print_accel, print_mass;  /* used for printing */

   double mass = 0.0;
   double t = 0.000000;
   double max_accel = 0.0;
   double t_max_accel = 0.0;
   double min_accel = 0.0;
   double t_min_accel = 0.0;
   double max_vel = 0.0;
   double t_max_vel = 0.0;
   double max_alt = 0.0;                 /* kjh added to save max alt */
   double max_t   = 0.0;                 /* kjh added to save time to max alt */
   double drag    = 0.0;                 /* kjh added to print Drag in Nt */

   double old_vel = 0.0;                 /* kjh added to avg vel in interval */
   double avg_vel = 0.0;                 /* kjh ditto                        */

   double sum_o_thrust = 0.0 ;           /* kjh added to reduce pro mass ~ thrust */

   double old_thrust = 0.0;              /* last engine thrust  from table */
   double old_time = 0.0;                /* last engine thrust time  from table */
   double d, m1;                         /* temp vars */

   int print_index = 0;                  /* used for print loop */
   int launched = 0;                     /* indicates rocket has lifted off */

   double delta_t = 0.001;               /* Time interval - 1us */
   int ten_over_delta_t = 100 ;
   double r ;                            /* rho == Air Density for drag calc */
   double y;

/* double air_density();                 /* kjh put this inline */

   double drag_constant = 0.0 ;          /* compute once-per-stage */
   double coast_time = 0.00;             /* kjh to coast after burnout */

   double vcoff = 0.00 ;
   double acoff = 0.00 ;
   double tcoff = 0.00 ;   /* kjh added for cutoff data */

/* double mach0_8 ;
   double mach1_2 ;
 */
   double dT      ;                      /* change in temp vs altitude */

/* mach0_8 = mach1_0 * 0.8;
   mach1_2 = mach1_0 * 1.2;
 */
   r = Rho_0 ;

   stage_wt = stages[this_stage].totalw;

   stage_engcnum = stages[this_stage].engcnum;
   mass = rocketwt;

   /*
   for ( j=0 ; j < stagenum ; j++ )
      fprintf ( stream, "%cStage Weight [%d]:  %9.4f\n", ch1, j, stages[j].totalw );
    */

   /* What is the effective Diameter */

   for (j = 0; j < stagenum; j++)
   {
      stage_diam = stages[j].maxd;
      drag_coff  = stages[j].cd ;                  /* kjh Added This */

      if (j > 0)
      {
         if ( stage_diam < stages[j-1].maxd)
            stage_diam = stages[j-1].maxd;

         if ( drag_coff < stages[j-1].cd )         /* kjh added this too */
            drag_coff = stages[j-1].cd ;
      }
   }

   d = stage_diam * IN2M ;

   /* c = r * M_PI * drag_coff * d * d * 0.125;   */

   drag_constant = 0.5 * drag_coff * (( M_PI * d * d * 0.25 ) + fins[this_stage].area ) ;

   c = r * drag_constant ;

   /* kjh wants to see thrust at t=0 if there is any ... */

   if ( e_info[0].thrust[0] == 0.0 )      /*    .thrust [ evens ] = Time */
   {
      thrust = e_info[0].thrust[1] ;      /*    .thrust [ odds ] = Thrust */

      if ( thrust != 0.0 )
         accel  = (( thrust - drag ) / mass) - G ;
      else
         accel = 0.0 ;

      print_alt = alt * M2FT;
      print_vel = vel * M2FT;
      print_accel = accel * M2FT;
      print_mass = mass * 1000;           /* I want my Mass in Grams */

/*    if (verbose)
         fprintf(stream," %4.1lf %10.1lf %10.1lf %10.1lf %11.2lf %10.3lf %10.3lf %6.4f\n",
                t, print_alt, print_vel, print_accel, print_mass, thrust, drag, r );
 */
      if (verbose)
         fprintf(stream," %4.1lf %10.1lf %10.1lf %10.1lf %11.2lf %10.3lf %10.3lf\n",
                t, print_alt, print_vel, print_accel, print_mass, thrust, drag );

      print_index = 0;
      thrust = 0 ;
   }

   /* Launch Loop */

   for(;;)
   {
      /* Calculate decreasing air density */

/*    r = air_density (alt,site_alt,base_temp);  */

/*    y = alt+site_alt ;                         */
      y = alt ;

      if ( y > SPACEALT )
         r = 0 ;
      else if ( y > MAXALT )
      {
         /* r = 1.7187 * exp ( -1.5757e-4 * y ) ; */
         r = 1.9788 * exp ( -1.5757e-4 * y ) ;
      }
      else
      {
         r = Rho_0 * exp ( 4.255 * log ( 1 - ( y * 2.2566e-5 ))) ;
      }

#ifdef TEMP_CORRECTION

       dT = ISAtemp ( base_temp, y ) ;

      mach1_0 = sqrt ( MACH_CONST * dT );

#endif

      /* c = r * M_PI * drag_coff * d * d * 0.125;      /* kjh changed this */

      c = r * drag_constant ;

      t += delta_t;
      stage_time += delta_t;

      /* handle staging, if needed */

      if ((t > stages[this_stage].end_stage) && (this_stage < stagenum-1))
      {
          thrust_index = 0;
          old_thrust = 0.0;
          sum_o_thrust = 0.0 ;
          old_time = 0.0;

/*        mass = rocketwt - stage_wt;         */
          mass = ( rocketwt -= stage_wt );   /* kjh 95-10-29 */

          this_stage++;
          stage_wt = stages[this_stage].totalw;

          stage_engcnum = stages[this_stage].engcnum;
          stage_time = burn_time = 0;

          for (j = this_stage; j < stagenum; j++)
          {
              stage_diam = stages[j].maxd;
              drag_coff  = stages[j].cd ;                /* kjh Added This */

              if (j > this_stage)
              {
                  if (stage_diam < stages[j-1].maxd)
                      stage_diam = stages[j-1].maxd;

                  if ( drag_coff < stages[j-1].cd )      /* kjh added this too */
                     drag_coff = stages[j-1].cd ;
              }
          }
          /*       1                                              */
          /*  c = --- * M_PI * d ^ 2 * R * k                        */
          /*       8                                              */
          /*                                                      */
          /*        1                                             */
          /*     = --- * PI * r ^ 2 * R * k                       */
          /*        2                                             */
          /*                                                      */
          /*                     m^2 * kg                         */
          /*     =  A * R * k   ----------                        */
          /*                     m^3                              */
          /*                                                      */
          /*        kg                                            */
          /*     = ----                                           */
          /*         m                                            */
          /*                                                      */

           d = stage_diam * IN2M;

           /*          c = r * M_PI * drag_coff * d * d * 0.125; */

           drag_constant = 0.5 * drag_coff * (( M_PI * d * d * 0.25 ) + fins[this_stage].area ) ;

           c = r * drag_constant;

          fprintf(stream,"%cStage %d Ignition at %5.2f sec.\n", ch1, this_stage+1, t );
      }

      /* Handle the powered phase of the boost */

      if ((t >= stages[this_stage].start_burn) &&
          (t <= stages[this_stage].end_burn))
      {

        burn_time +=  delta_t;               /* add to burn time */

        /* see if we need to use the next thrust point */
        /* All times are relative to burn time for these calculations */

        if (burn_time > e_info[stage_engcnum].thrust[thrust_index])
        {
            old_time = e_info[stage_engcnum].thrust[thrust_index];

            thrust_index++;

            old_thrust = e_info[stage_engcnum].thrust[thrust_index];

            thrust_index++;
        }
        /*

           Logic to smooth transision between thrust points.
           Transisions are linear rather than discontinuous.
        */

        thrust = e_info[stage_engcnum].thrust[thrust_index + 1] - old_thrust;

        thrust *=               (burn_time - old_time) /
                    ( e_info[stage_engcnum].thrust[thrust_index] - old_time );

        thrust += old_thrust;

        thrust *= stages[this_stage].engnum;

        /* kjh changed this to comsume propellant at thrust rate */

        sum_o_thrust += ( thrust * delta_t );

        m1 =                       sum_o_thrust /
              ( e_info[stage_engcnum].ntot * stages[this_stage].engnum );

        m1 *= e_info[stage_engcnum].m2 * stages[this_stage].engnum ;

        /*       This is the Original Method       */
        /*                                         */
        /*       m1 = (e_info[stage_engcnum].m2 / e_info[stage_engcnum].t2) * delta_t; */
        /*       stage_wt -= m1;                   */
        /*       mass = rocketwt -= m1;            */
        /*                                         */
        /*       fprintf ( stderr, "Sum ( %f ) = %10.2f  ;  Mass = %10.6f\n", burn_time, sum_o_thrust, m1 ); */

        mass = rocketwt - m1 ;

      }
      else
      {
        thrust = 0.0;

         if (( tcoff == 0.0 ) && ( this_stage == ( stagenum - 1 )))
         {
            vcoff = vel ;
            acoff = alt ;
            tcoff = t ;
         }
      }

       /*
       Crude approximations for MACH 1 Transition.
       the drag bias will be applied to the subsonic value.
       It will be equal to 1.0 for velocities less than MACH 0.8.
       From MACH 0.8 to MACH 1.0 it will increase linearly to 2.0 times
       the subsonic value.  From MACH 1.0 to MACH 1.2 it will decrease to
       1.5 times the subsonic value.  Above MACH 1.2 it will remain at
       a value of 1.5
       */

      avg_vel = ( old_vel + vel ) / 2 ;        /* kjh added this */

      /*    kjh Added M,C&B Model for TransSonic Region */

      drag_bias = DragDiverge ( Nose, mach1_0, vel ) ;

      /*    kjh replaced this with DragDiverge */

/*    if (vel < mach0_8)
        drag_bias = 1;
      else if (vel < mach1_0)
        drag_bias = (1.0 + ((vel - mach0_8) / (mach1_0 - mach0_8)));
      else if (vel < mach1_2)
        drag_bias = (2.0 - 0.5*((vel - mach1_0) / (mach1_2 - mach1_0)));
      else
        drag_bias = 1.5;
 */

      cc = c * drag_bias;

      /* Simple Newton calculations                      */
      /* kjh changed for coasting after burnout          */
      /*                                                 */
      /* cc                         = kg / m             */
      /* accel                      = m / sec^2          */
      /*                                                 */
      /* kg  *    m *    m                m              */
      /* -------------------------  =  ------            */
      /*  m  *  sec *  sec *   kg       sec^2            */

      /* kjh added to compute drag and report it in N    */

/*    drag = - ( cc * vel * vel ) ;                                         */
      drag = - ( cc * avg_vel * avg_vel ) ;    /* kjh changed this 05-23-96 */

      if (( launched ) && ( vel <= 0 ))
      {
         drag = - drag ;
         accel = ( drag / mass ) - G;             /* kjh added this */
      }
      else
         accel = (( thrust + drag ) / mass) - G;

      old_vel = vel ;                             /* kjh added this */

      vel = vel + accel * delta_t;

      alt = alt + vel * delta_t;

      /* test for lift-off and apogee */

      if ( vel > 0 )
          launched = 1;                 /* LIFT-OFF */

      else if ( !launched && ( vel < 0 ))
          alt = vel = accel = 0;        /* can't fall off pad! */

      else if ( launched && ( vel < 0 ))
      {
        coast_time += delta_t;       /* time past burnout  */

        if (( alt <= 0.0 ) || ( coast_time > coast_base )) /* kjh to coast a while */
        {
          break;                        /* apogee, all done */
        }
      }

      if ((alt <= Rod) && ( vel > 0 ))
      {
        t_rod = t;
        v_rod = vel * M2FT;
      }

      /* do max evaluations */

      if (accel > max_accel)
      {
         max_accel = accel;
         t_max_accel = t ;
      }
      else if ( accel < min_accel )
      {
         min_accel = accel;
         t_min_accel = t ;
      }

      if (vel > max_vel)
      {
         max_vel = vel;
         t_max_vel = t ;
      }

      if (alt > max_alt)
      {
         max_alt = alt;
         max_t = t;
      }

      /* See if we need to print out the current values */

      if ((++ print_index ) == ten_over_delta_t )
      {
         print_index = 0;
         print_alt = alt * M2FT;
         print_vel = vel * M2FT;
         print_accel = accel * M2FT;
         print_mass = mass * 1000 ;             /* Gimme my Mass in Grams */
      /*
         if (verbose)
            fprintf(stream," %4.1lf %10.1lf %10.1lf %10.2lf %11.2lf %10.3lf %10.3lf %10g %7.4f\n",
                t, print_alt, print_vel, print_accel, print_mass, thrust, drag, r, mach1_0 );
      */
         if (verbose)
            fprintf(stream," %4.1lf %10.1lf %10.1lf %10.2lf %11.2lf %10.3lf %10.3lf\n",
                t, print_alt, print_vel, print_accel, print_mass, thrust, drag );

      }
   }
   if (print_index != 0)
   {
      print_index = 0;
      print_alt = alt * M2FT;
      print_vel = vel * M2FT;
      print_accel = accel * M2FT;
      print_mass = mass * 1000 ;
   /*
      fprintf(stream," %5.2lf %9.1lf %10.1lf %10.2lf %11.2lf %10.3lf %10.3lf %6.4f\n",
                        t-delta_t, print_alt, print_vel, print_accel, print_mass, thrust, drag, r );
    */
      if ( verbose )
         fprintf(stream," %5.2lf %9.1lf %10.1lf %10.2lf %11.2lf %10.3lf %10.3lf\n",
                           t-delta_t, print_alt, print_vel, print_accel, print_mass, thrust, drag );
   }
   print_alt = max_alt * M2FT;              /* kjh changed for coasting */
   print_vel = vel * M2FT;
   print_accel = accel * M2FT;
   print_mass = mass / OZ2KG;
   fprintf(stream, "%c\n%cMaximum altitude attained = %.1lf feet (%.1lf meters).\n",
      ch1,ch1, print_alt, max_alt);
   fprintf(stream, "%cTime to peak altitude =     %.2lf seconds.\n", ch1, max_t);
   fprintf(stream, "%cMaximum velocity =          %.1lf feet/sec at %.2lf sec.\n",
       ch1, max_vel * M2FT, t_max_vel );
   fprintf(stream, "%cCutoff velocity =           %.1lf feet/sec at %.1lf feet ( %.2lf sec ).\n",
      ch1, vcoff*M2FT, acoff*M2FT, tcoff ) ;
   fprintf(stream, "%cMaximum acceleration =      %.1lf feet/sec^2 at %.2lf sec.\n",
      ch1, max_accel * M2FT, t_max_accel );
   fprintf(stream, "%cMinimum acceleration =      %.1lf feet/sec^2 at %.2lf sec.\n",
      ch1, min_accel * M2FT, t_min_accel );
   fprintf(stream, "%cLaunch rod time =  %.2lf,  rod len   = %.1lf,       velocity  = %.1lf\n",
           ch1, t_rod, Rod*M2FT, v_rod);
   fprintf(stream, "%cSite Altitude =   %5.0lf,  site temp = %.1lf F\n",
           ch1, site_alt*M2FT, (( base_temp - 273.15 ) * 9 / 5 ) + 32 ) ;
   fprintf(stream, "%cBarometer     =   %.2f,  air density = %.4lf,  Mach vel  = %.1lf\n",
           ch1, baro_press, Rho_0, M2FT * sqrt ( MACH_CONST * base_temp )) ;
   fclose(stream);
}

/*************************************************************************/
int main ( argc, argv )
int    argc;
char * argv[];
/*************************************************************************/
{
   char ans[3];
   int i;
   int DeBug = 0 ;
   int argp = 1 ;

   char * p ;           /* v4.1 temp */

   printf("\nRASP - Rocket Altitude Simulation Program V%s\n\n", VERSION);

   if ( argc > argp )
   {
      if ( * argv [argp] == '-' )
      {
         if (( * ++ argv [argp] == 'q' ) || ( * argv [argp] == 'Q' ) ||
             (    * argv [argp] == 's' ) || ( * argv [argp] == 'S' ))
         {
            verbose = FALSE;
         }
         else if (( * argv [argp] == 'd' ) || ( * argv [argp] == 'D' ))
         {
            DeBug = TRUE;
         }
         argp ++ ;
      }
   }

   /* v4.1 do the Home bit */

   if (( p = getenv ( "RASPHOME" )) != (char *) NULL )
      RaspHome = strdup ( p ) ;
   else
      RaspHome = (char *) NULL ;

   (void) BaseName ( RASP_FILE_LEN, PrgName, argv [0] ) ;

   if ( strcmp ( PrgName, argv [0] ) == 0 )
      WhereIs ( RASP_FILE_LEN, PrgName, argv [0], NULL, NULL ) ;
   else
      strncpy ( PrgName, argv [0], RASP_FILE_LEN );/* fqpn in argv [0]   */

   WhereIs ( RASP_FILE_LEN, ename, DFILE, RaspHome, PrgName ) ; 

   (void) DirName ( EngHome, ename ) ;             /* set homedir        */

   if ( DeBug )
   {
   printf ( "RASP Home = %s\n", (RaspHome == (char *) NULL ) ? "" : RaspHome) ;
   printf ( "Eng Home  = %s\n", EngHome ) ;
   printf ( "Prog Name = %s\n", PrgName ) ;
   printf ( "Eng File  = %s\n", ename ) ;
   }

   /*  kjh initialized the stage info */

   rname [ 0 ] = '\0' ;
   oname [ 0 ] = '\0' ;

   destnum = 1;
   bname [ 0 ] = '\0' ;
   stagenum = 1 ;
   faren_temp = 59;
   site_alt = LAUNCHALT / M2FT ;
   baro_press = STD_ATM ;
   Rod = ROD ;
   Nose = 1;

   for ( i = 0 ; i < MAXSTAGE ; i++ )
      stages[i].engnum = 1 ;       /* # of engines in stage */

   /* this is the batch mode block ( see n.c ) */

   if ( argc > argp )
   {
      while ( argc > argp )
         BatchFlite ( argv [argp++] ) ;

      exit ( 0 ) ;
   }
   else
   {
      for (;;)
      {
         rocketwt = 0;
         nexteng = 0;
         choices();
         calc();

         /* kjh changed this */

         strcpy ( ans, "Y" ) ;     /* v4.2 no need for strncpy here */

         GetStr ( "\nDo Another One", ans, 2 ) ;

         if (( strncmp ( ans,"y",1 ) == 0 ) || ( strncmp ( ans,"Y", 1 ) == 0 ))
         {
            printf ( "\n" );
            continue;
         }
         else
            exit( 0 );
      }
   }
}
/***********************************************************************/
int GetInt ( Prompt, Default)
   char * Prompt ;
   int Default ;
/***********************************************************************/
{

   int GotOne = 0 ,
      i, l ;

   while ( ! GotOne )
   {
      fprintf ( stdout, "%s [%d]:  ", Prompt, Default )  ;
      fgets ( EntryStr, MAXINTLEN, stdin ) ;

      l = strlen ( EntryStr ) - 1 ;

      EntryStr [l] = '\0' ;

      GotOne = 1 ;

      if ( l > 0 )
      {
         for ( i = 0 ; i < l ; i++ )
         {
            if ( ! ( isdigit ( EntryStr [ i ] )))
            {
/*             fprintf ( stderr, "\a\a\a" ) ;         */
               GotOne = 0 ;
            }
         }
      }
   }

   return (( l == 0 ) ? Default : atoi ( EntryStr ));

}
/***********************************************************************/
long GetLong ( Prompt, Default)
   char * Prompt ;
   long Default ;
/***********************************************************************/
{

   int GotOne = 0 ;
   int i , l ;
   long atol ( );

   while ( ! GotOne )
   {
      fprintf ( stdout, "%s [%l]:  ", Prompt, Default ) ;
      fgets ( EntryStr, MAXLONGLEN, stdin ) ;

      l = strlen ( EntryStr ) - 1 ;

      EntryStr [l] = '\0' ;

      GotOne = 1 ;

      if ( l > 0 )
      {
         for ( i = 0 ; i < l ; i++ )
         {
            if ( ! ( isdigit ( EntryStr [ i ] )))
            {
/*             fprintf ( stderr, "\a\a\a" ) ;      */
               GotOne = 0 ;
            }
         }
      }
   }
   return (( l == 0 ) ? Default : atol ( EntryStr ));
}
/***********************************************************************/
double GetDbl ( Prompt, Default)
       char * Prompt ;
       double Default ;
/***********************************************************************/
{

   int GotOne = 0;
   int l ;
   int isfloat () ;

   while ( ! GotOne )
   {
      fprintf ( stdout, "%s [%.2f]:  ", Prompt, Default ) ;
      fgets ( EntryStr, MAXDBLLEN, stdin ) ;

      l = strlen ( EntryStr ) - 1 ;          /* fgets returns the \n */

      EntryStr [l] = '\0' ;

      GotOne = 1 ;

      if ( l > 0 )
      {
         if ( ! ( isfloat ( EntryStr )))
         {
/*          fprintf ( stderr, "\a\a\a" ) ;      */
            GotOne = 0 ;
         }
      }
   }
   return (( strlen ( EntryStr ) == 0 ) ? Default : atof ( EntryStr )) ;

}
/***********************************************************************/
int GetStr ( Prompt, Default, NumChr )
   char * Prompt ;
   char * Default ;
   int    NumChr ;
/***********************************************************************/
{

   fprintf ( stdout, "%s [%s]:  ", Prompt, Default ) ;
   fgets ( EntryStr, NumChr, stdin ) ;

   EntryStr [ strlen ( EntryStr ) -1 ] = '\0' ;

   if ( strlen ( EntryStr ) > 0 )
      strncpy ( Default, EntryStr, NumChr ) ;

   return ( strlen ( Default )) ;

}
/***********************************************************************/
int isfloat ( InStr )
   char * InStr ;
/***********************************************************************/
{

   char * p ;

   for ( p = InStr ; p < ( InStr + strlen ( InStr )) ; p ++ )
      if ( strchr ( FloatChars, * p ) == NULL )
         return 0 ;

   return -1 ;
}
/***********************************************************************/
int FindNose ( Nose )
    char  * Nose ;
/***********************************************************************/
{
   int i, j, k, l ;

   int GotOne = 0 ;

   for ( i = 0 ; i < ( l = strlen ( Nose )) ; i++ )
      if ( isupper ( Nose [i] ))
         Nose [i] = tolower ( Nose [i] );

   for ( i = 0 ; i < NUMNOSES ; i++ )
   {
      k = strlen ( Noses [ i ].name ) ;

      for ( j = 0 ; ( j < l && j < k ) ; j++ )
         if ( Nose [ j ] != Noses [ i ].name [ j ] )
            break ;

      if ( j == l )
      {
         GotOne = i ;
         break ;
      }
   }

   return ( GotOne ) ;
}
/***********************************************************************/
int GetNose ( Prompt, Default)
    char  * Prompt ;
    int     Default ;
/***********************************************************************/
{
   int GotOne = 0;
   int i, j, k, l ;

   char Temp [ MAXSTRLEN ] ;

   Proper ( Temp, Noses [ Default ].name ) ;

   while ( ! GotOne )
   {
      fprintf ( stdout, "%s [%s]:  ", Prompt, Temp ) ;
      fgets ( EntryStr, MAXSTRLEN, stdin ) ;

      l = strlen ( EntryStr ) - 1 ;          /* fgets returns the \n */

      if ( l <= 0 )
         return ( Default ) ;

      EntryStr [l] = '\0' ;

      GotOne = FindNose ( & EntryStr ) ;

   }
   return ( GotOne ) ;

}
/***********************************************************************/
int Proper ( OutStr, InStr )
    char  * OutStr ;
    char  * InStr ;
/***********************************************************************/
{
   int   i = 0,
         l;

   if (( l = strlen ( InStr )) > 0 )
   {

      if ( islower ( InStr [ i ] ))
         OutStr [ i ] = toupper ( InStr [ i ] ) ;
      else
         OutStr [ i ] = InStr [ i ] ;

      i ++ ;

      while ( i < l )
      {
         if ( isupper ( InStr [ i ] ))
            OutStr [ i ] = tolower ( InStr [ i ] ) ;
         else
            OutStr [ i ] = InStr [ i ] ;

         i ++ ;
      }
   }

   OutStr [ l ] = '\0' ;

   return ( l ) ;
}
/***********************************************************************/
double DragDiverge ( Type, Mach_1, Velocity )
       int Type ;
       double Mach_1 ;
       double Velocity ;
/***********************************************************************/
{

   double MachNumber ;
   double Diverge ;

   MachNumber = Velocity / Mach_1 ;

   if (( MachNumber <=  0.9 ) || ( MachNumber <= 0.0 ))
      return ( 1.0 ) ;

   if ( Noses [ Type ].form == 2 )           /* Rounded Noses */
   {
      if ( MachNumber <= 1.2 )
      {
         Diverge = 1.0 + 4.88 * pow ((( double ) ( MachNumber - 0.9 )), ( double ) ( 1.1 )) ;
      }
      else if ( MachNumber < 2.0 )
      {
         Diverge = 2.0 + 0.30 * exp (( double ) ( -5.75 * ( MachNumber - 1.2 ))) ;
      }
      else
      {
         Diverge = 2.0 ;
      }
   }
   else                                      /* Sharp Noses */
   {
      if ( MachNumber <= 1.05 )
      {
         Diverge = MachNumber - 0.9 ;
         Diverge *= Diverge ;
         Diverge = 1.0 + 35.5 * Diverge ;
      }
      else if ( MachNumber < 2.0 )
      {
         Diverge = 1.27 + 0.53 * exp (( double ) ( -5.2 * ( MachNumber - 1.05 ))) ;
      }
      else
      {
         Diverge = 1.27 ;
      }
   }
   return ( Diverge );
}
/***********************************************************************/
double ISAtemp ( BaseTemp, Alt )
/***********************************************************************/
   double BaseTemp ;
   double Alt ;
/***********************************************************************/
{

   double dT = 0 ;

   if ( Alt <= 11000 )
      dT = BaseTemp - ( Alt * 0.0065 ) ;
   else if ( Alt <= 20000 )
      dT = 216.65 ;
   else if ( Alt <= 32000 )
      dT = 228.65 + (( Alt - 32000 ) * 0.0010 ) ;
   else if ( Alt <= 47000 )
      dT = 228.65 + (( Alt - 47000 ) * 0.0028 ) ;
   else if ( Alt <= 51000 )
      dT = 270.65 ;
   else if ( Alt <= 71000 )
      dT = 214.65 - (( Alt - 71000 ) * 0.0028 ) ;
   else if ( Alt <= 84852 )
      dT = 186.95 - (( Alt - 84852 ) * 0.0020 ) ;
   else
      dT = 186.95 ;

   if ( dT < 0 ) dT = 0.0 ;

   return ( dT ) ;

   /*
   H [ 0] = 0         ;  T [ 0] = 288.15  ; L [ 0] = -6.5
   H [ 1] = 11000     ;  T [ 1] = 216.65  ; L [ 1] = -6.5
   H [ 2] = 11000.1   ;  T [ 2] = 216.65  ; L [ 2] = 0
   H [ 3] = 20000     ;  T [ 3] = 216.65  ; L [ 3] = 0
   H [ 4] = 20000.1   ;  T [ 4] = 216.65  ; L [ 4] = 1.0
   H [ 5] = 32000     ;  T [ 5] = 228.65  ; L [ 5] = 1.0
   H [ 6] = 32000.1   ;  T [ 6] = 228.65  ; L [ 6] = 2.8
   H [ 7] = 47000     ;  T [ 7] = 270.65  ; L [ 7] = 2.8
   H [ 8] = 47000.1   ;  T [ 8] = 270.75  ; L [ 8] = 0.0
   H [ 9] = 51000     ;  T [ 9] = 270.65  ; L [ 9] = 0.0
   H [10] = 51000.1   ;  T [10] = 270.65  ; L [10] = -2.8
   H [11] = 71000     ;  T [11] = 214.65  ; L [11] = -2.8
   H [12] = 71000.1   ;  T [12] = 214.65  ; L [12] = -2.0
   H [13] = 84852     ;  T [13] = 186.95  ; L [13] = -2.0
   */
}
