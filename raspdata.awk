BEGIN {

   Lowers = "abcdefghijklmnopqrstuvwxyz"
   Uppers = "ABCDEFGHIJKLMNOPQRSTUVWXYZ"

   Lines = 0

   Mach = 1116.6

   PrmFile = "raspdata.prm"

   while (( getline < PrmFile ) > 0 )
   {
      if ( $1 == "capt" )
         Capt = substr ( $0, index ( $0, $2 ))
      else if ( $1 == "geez" )
         Geez = $2
      else if ( $1 == "vtype" )
         VType = $2
      else if ( $1 == "sort" )
         Sort = $2
      else if ( $1 == "imp" )
         Imp = $2
      else if ( $1 == "done" )
         break
   }

   Gee =   32.17
   MinGee = 0.00
   MaxGee = 0.00

   AvgImp = ""

}
{

   if ( index ( $1, "#" ) == 1 )
   {
      if ( index ( $0, "#Stage  Engine" ) == 1 )
      {
         getline ; getline ; getline

         File = FILENAME

         Stage  = $2+0

         if ( Stage == 1 )
         {
            # NumMot  = substr ( $3, 2 ) + 0
            # Motor   = $4
            # DMass   = $5
              LMass   = sprintf ( "%7.1f", $6+0 )
            # DDiam   = $7
            # EDiam   = $8
            # Cd      = $9
         }

      }
      else if (( $1 == "#Type" ) && ( Stage == 1 ))
      {
         getline ; getline

         Eng = MotorStr( substr ( $1, 2 ), $2 )

         It  =  (( $4+0.0 ) >= 10000 ) ? sprintf ( "%7.0f", $4 ) : \
                                         sprintf ( "%7.1f", $4 )
         Tb  = $6+0

      }
      else if ( index ( $0, "#Maximum altitude" ) == 1 )
         Alt = $5 + 0
      else if ( index ( $0, "#Time to peak" ) == 1 )
         Ta = $6 + 0
      else if ( index ( $0, "#Maximum velocity" ) == 1 )
         V = $4 + 0
#     else if ( index ( $0, "#Cutoff velocity" ) == 1 )
#        Tb = $(NF-2) + 0
      else if ( index ( $0, "#Maximum acceleration" ) == 1 )
         MaxGee = $4+0
      else if ( index ( $0, "#Minimum acceleration" ) == 1 )
         MinGee = $4+0
      else if ( index ( $0, "#Launch rod" ) == 1 )
         Rod = $(NF) + 0
      else if ( index ( $0, "#Barometer" ) == 1 )
      {
         Xach = $(NF) + 0
         DumpData( )
      }
   }
}
END {

   DumpData()

}
function DumpData( )
{

   if ( Eng != "" )
   {
      if ( Xach != 0.0 )
         Mach = Xach

      if ( VType == "M" )
         Vel = sprintf ( "%5.2f", V / Mach )
      else if ( V  > 99.49 )
         Vel = sprintf ( "%5.0f", V )
      else
         Vel = sprintf ( "%5.1f", V )

      Key = MakeKey( Sort, Vel, Alt )

      if ( Imp != "T" )
         It = LMass

      if ( Geez == "T" )
      {
         GStr = sprintf ( "%4.1f (%4.1f)", MaxGee/Gee, -MinGee/Gee )

         if ( Imp != "T" )
         {
            printf ( "%s|%-10s%7s  %-11s   %5.1f  %5s  %5.0f  %5.1f  %5.1f\n", \
                     Key, Eng,  It,    GStr,  Rod,   Vel, Alt, Ta, Ta-Tb )
         }
         else
         {
            printf ( "%s|%-10s%7s  %-11s   %5.1f  %5s  %5.0f  %5.2f  %5.1f  %5.1f\n", \
                     Key, Eng,  It,    GStr,  Rod,   Vel, Alt, Tb, Ta, Ta-Tb )
         }

      }
      else
      {
         if ( Imp != "T" )
         {
            printf ( "%s|%-10s%7s  %5.1f  %5s  %5.0f  %5.2f  %5.1f  %s\n", \
                     Key, Eng, It, Rod, Vel, Alt, Tb, Ta-Tb, Del )
         }
         else
         {
            printf ( "%s|%-10s%7s  %5.1f  %5s  %5.0f  %5.2f  %5.1f  %5.1f  %s\n", \
                     Key, Eng, It, Rod, Vel, Alt, Tb, Ta, Ta-Tb, Del )
         }
      }
   }
   Eng = ""
}
function MakeKey( SortOrder, Vel, Alt,      c )
{

   c = ToUpper( substr ( SortOrder, 1, 1 ))

   if ( c == "I" )
      return ( sprintf ( "%12.2f", It ))
   else if ( c == "V" )
      return ( sprintf ( "%12f", Vel ))
   else if ( c == "G" )
      return ( sprintf ( "%12.2f", MaxGee - MinGee ))
   else if ( c == "M" )
      return ( AvgImp )
   else if ( c == "F" )
   {
      N = split ( File, Foo, "\\/" )
      Eng = Foo[N]
      return ( sprintf ( "%12s", Foo [N] ))
   }
   else if ( c == "X" )
   {
      N = split ( File, Foo, "." )
      Eng = Foo[N]
      return ( sprintf ( "%12s", Foo [N] ))
   }
   else
      return ( sprintf ( "%12.2f", Alt ))

}
function MotorStr( Motor, Mfg,         Code, p, Suffix )
{
   if (( p = index ( Mfg, "-" )) > 0 )
   {
      Code = EngineMfg( substr ( Mfg, 1, p-1 ))
      Suffix = ProType( substr ( Mfg, p+1 ))
   }
   else
   {
      Code = EngineMfg( Mfg )
      Suffix = ""
   }

   AvgImp = sprintf ( "%s%011d", substr ( Motor, 1, 1 ), substr ( Motor, 2 )+0 )

   return ( sprintf ( "%s-%s%s", Code, Motor, Suffix ))
}
function EngineMfg( Code, RetCode,  p )
{
   RetCode = Code

   if ( Code == "E" )
      RetCode = "ES"
   else if ( Code == "F" )
      RetCode = "FS"
   else if ( Code == "V" )
      RetCode = "VL"
   else if ( Code == "P" )
      RetCode = "AP"
   else if (( Code == "A" ) || ( Code == "AT" ) || ( Code == "ISP" ))
      RetCode = "AT"
   else if (( Code == "K" )  || ( Code == "KO" ) || \
            ( Code == "TR" ) || ( Code == "TRM" ))
   {
      RetCode = "KO"
   }
   else
      RetCode = ToUpper( substr ( sprintf ( "%s ", Code ), 1, 2 ))

   return RetCode
}
function ProType( Code )
{
   RetCode = Code

   if ( Code == "BJ" )
      RetCode = "J"
   else if ( Code == "WL" )
      RetCode = "W"
   else if ( Code == "BT" )
      RetCode = "T"

   return RetCode
}
function ToUpper( InStr,    OutStr, i, c, p )
{
   OutStr = ""

   for ( i = 1 ; i <= length ( InStr ) ; i++ )
   {
      c = substr ( InStr, i, 1 )

      p = index ( Lowers, c )

      if ( p == 0 )
         OutStr = sprintf ( "%s%s", OutStr, c )
      else
         OutStr = sprintf ( "%s%s", OutStr, substr ( Uppers, p, 1 ))
   }
   return OutStr
}
