/*
 * program  : night sky
 *
 * abstract : this procedurally generates a night sky (the visible stars), preparing chart(s) of the night sky in a
 *            variety of formats.  The default projection is the mollweide projection.
 * 
 * written  : gkhuber Apr 2015
 * modified : gkhuber Dec 2026 major modifications to entire program.  Notable changes:
 *            (1) update to using C++20 as the language standard.
 *            (2) updated to version 2.0 of the logging class (CLogger)
 *            (3) added support for command line arguments
 *            (4) added orbital parameters for the main planet - used to get correct ecliptic location and plot
 *            (5) see individual function for other modification
*/



#include "nighsky.h"
#include "console.h"
#include "logger.h"
#include "XGetopt.h"

#include <algorithm>
#include <iostream>

#include <QtWidgets/QApplication>

void showVersion(const char*);
void showHelp(const char*);
bool isInteger(const char*);

int main(int argc, char *argv[])
{
  int ret = -1;
  std::string confFile = "";                      // config file
  int32_t seed = 0xFFFFFFFF;                      // default value 
  int32_t dbgLevel = CLogger::level::WARNING;
  int32_t choice = -1;

  while (-1 != (choice = getopt(argc, argv, "c:s:dvh")))
  {
    switch (choice)
    {
      case 'c':                          // handle using a configuration file instead of default location
        confFile = std::string(optarg);
        break;

      case 's':                          // handles passing in the PRNG seed on command line
        if(isInteger(optarg))
        {
          seed = atoi(optarg);
        }
        break;

      case 'd' :                         // increase verbosity of debug output
        dbgLevel = std::clamp(dbgLevel, 0, static_cast<int32_t>(CLogger::level::NOTICE));
        break;

      case 'v':
        showVersion(argv[0]);
        exit(EXIT_SUCCESS);

      case '?':

        [[fallthrough]];
      case 'h':
        showHelp(argv[0]);
        exit(EXIT_SUCCESS);
    }
  }

  allocConsole();
    
  QApplication a(argc, argv);
  
  CLogger::getInstance()->setLevel(CLogger::level::INFO);                      
  CLogger::getInstance()->regOutDevice(cmdLine, cmdColorOut);
  CLogger::getInstance()->outMsg(cmdLine, CLogger::level::INFO, "Logging engine initialized");

  nightSky w(seed,confFile);
    
  w.show();
    
  ret = a.exec();

  CLogger::getInstance()->outMsg(cmdLine, CLogger::level::INFO, "Loggine engine shutting down");
  CLogger::delInstance();

  deallocConsole();

  return ret;
}



/**********************************************************************************************************************
 * Function: showVersion
 *
 * Abstract: displays version information and then exits
 *
 * Input   : name -- [in] a C-string containing the name of the program
 *
 * Returns : void
 *
 * Written : Dec 2026 (gkhuber)
 *********************************************************************************************************************/
void showVersion(const char* name)
{
  std::cout << name << " a program to procedurally generate a night sky\n";
  std::cout << MAJOR << "." << MINOR << "." << PATCH << "\n";
}



/**********************************************************************************************************************
 * Function: showHelp
 *
 * Abstract: shows a brief help screen.  invoked by either passing the command line argument 'h' or by using an 
 *           unrecognized command line arguments
 *
 * Input   : name -- [in] a C-string containing the name of the program
 *
 * Returns : void 
 *
 * Written : Dec 2026 (gkhuber) 
 *********************************************************************************************************************/
void showHelp(const char* name )
{
  std::cout << name << " a program to procedurally generate a night sky\n";
  std::cout << "\nUsage " << name << " [options]\n";
  std::cout << "\n Options are: \n";
  std::cout << "c [file]          use [file] as the configuration file, instead of default location        \n";
  std::cout << "s [num]           use [num] as the integer seed for the pseudo-random number generator     \n";
  std::cout << "d                 increase the verbosity of debug/error output, can be used multiple times \n";
  std::cout << "v                 displays version information and exits                                   \n";
  std::cout << "h                 displays a show help screen (this screen) and exits.                     \n";

}



/**********************************************************************************************************************
 * Function: inInteger
 *
 * Abstract: returns true if the input string represents an integer value, i.e. contains only the digits 0-9.
 *
 * Input   : bp -- [in] a C-string containing the text representation of a string 
 *
 * Returns : void
 *
 * Written : Dec 2026 (gkhuber)
 *********************************************************************************************************************/
bool isInteger(const char* bp)
{
  bool res = false;
  const char* ep = bp + strlen(bp);

  return (ep == std::find_if(bp, ep, [](const char ch)->bool { return !isdigit(ch); }));
}