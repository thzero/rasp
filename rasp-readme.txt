all --

This is a doc to explain how to build and use rasp
on a unix ( linux ) box.

   1.  get the file:  rasp-v41.zip
   2.  make a home directory, for example
       /home/konrad/bin/rasp
   3.  cd /home/konrad/bin/rasp
   4.  unzip rasp-v41.zip 
   5.  type make

This will create two programs:  rasp and raspinfo

Rasp is the venerable flight simulator that I upgraded
a bit ( see the header notes is rasp.c ) and raspinfo
is a parser / report generator for rasp.eng - type files.

You might want to add an environment variable to your 
$HOME/.bashrc file like so:

   export RASPHOME=$HOME/bin/rasp

This way rasp can find your .eng files from wherever you
run it.

If you want to you could also add rasp to your PATH in 
$HOME/.bash_profile ( I do recommend you do this ) as follows:

   export PATH=$PATH:$HOME/bin/rasp

I added batch mode to rasp.  There is an example batch file
in vul.ovi.  ( a .ovi file is a flight batch file for program 
overt -- my as yet unfinished 6-DoF off-vertical simulator.  

Once you make the changes to $HOME/.bashrc, log off, log in
and cd to $HOME/bin/rasp.  

   1. edit vul.ovi
   2. change line 17 ( RaspHome ) to your actual
      RASPHOME or simply pound-out the line ( # )
   3. save and exit 
   4. Type:  rasp vul.ovi

This will produce some output on your screen and a set of
vul.* files ( one flight summary for each motor in vul.ovi )

Now you can create a motor-summary by typing:

   raspdata vul.[f-j]* > foo

Take a look at foo:

   more foo

You should see this:

         Spock's Johnson with AltAcc at Ocotillo on a Summer Day

                     DMass          42.61    oz
                     DDiam           2.23    in
                     EDiam           2.55    in
                     CD              0.46    
                     Rail            5.00    ft

                     SiteAlt       460.00    ft
                     SiteTemp       95.00    F
                     SiteBaro       29.43    inHg
                     SiteMach     1154.7     ft/sec
                     SiteRho         1.1271  Kg/m^3

Motor     Total I  Max (Min) Gs  V-Rod   VMax    Alt  TBurn   TAlt  Delay
========= =======  ============  =====  =====  =====  =====  =====  =====
AT-F50T      78.0   5.2 ( 1.1)    40.0    150    470   1.62    5.9    4.3
AT-G40W     114.1   3.9 ( 1.2)    34.3    188    844   3.03    8.3    5.3
AT-G64WR    120.0   6.1 ( 1.3)    38.5    230    938   1.88    8.3    6.5
AT-G80T     116.1   9.6 ( 1.4)    53.8    242    980   1.42    8.1    6.7
AT-G125     120.8   9.6 ( 1.5)    51.5    269   1066   1.00    8.3    7.3
AT-H128WR   155.9   7.6 ( 1.6)    44.5    312   1441   1.60    9.8    8.2
AT-G75JR    161.6   5.1 ( 1.5)    38.4    301   1463   2.23   10.2    8.0
AT-H238TR   163.3  18.5 ( 1.8)    71.6    357   1631   0.80    9.9    9.1
AT-H73JR    186.4   3.6 ( 1.5)    32.5    284   1633   3.68   11.3    7.6
AT-H97JR    184.7   5.9 ( 1.7)    39.6    334   1761   2.35   11.0    8.6
AT-H123WR   211.2   6.1 ( 1.8)    42.1    373   2131   2.60   12.0    9.4
AT-H180WR   212.2  11.7 ( 2.1)    54.0    433   2266   1.41   11.7   10.3
AT-H220TR   210.0  21.1 ( 2.2)    76.0    450   2303   0.95   11.5   10.6
AT-H242TR   234.6  11.3 ( 2.2)    55.6    463   2554   1.61   12.4   10.8
AT-H112JR   280.0   6.4 ( 2.1)    42.1    455   3004   3.40   14.1   10.7
AT-I161JR   333.6  12.0 ( 3.0)    59.4    609   3843   2.11   14.8   12.7
AT-I154JR   385.5  11.2 ( 2.9)    54.9    601   4369   3.46   16.1   12.6
AT-I195JR   480.0  15.8 ( 4.1)    68.1    780   5396   2.46   16.9   14.4
AT-I211WR   483.1  15.4 ( 4.8)    66.0    840   5599   2.28   17.0   14.7
KO-I400F    514.1  34.2 ( 5.2)    88.4    918   5702   1.15   16.8   15.6
AT-I284WR   554.4  20.6 ( 5.7)    76.8    951   6228   1.91   17.5   15.6
AT-I435TR   600.1  48.2 ( 6.9)   120.8   1070   6701   1.38   17.6   16.2
KO-I500F    670.0  29.2 ( 7.6)    87.8   1113   7166   1.45   18.4   17.0
AT-J350WR   700.0  37.2 ( 6.8)   104.7   1124   7439   2.00   18.5   16.5
AT-J570WR  1060.0  54.6 (12.3)   121.4   1386   9197   2.50   20.0   17.5

-- kjh ( konrad@netcom.com )

These are the release notes from the top of rasp.c 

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

