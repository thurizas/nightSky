
#include <winsock.h>                  // needed for htons

#include <QTableWidget>
#include <QDebug>
#include <QResizeEvent>
#include <QMessageBox>
#include <QFileDialog>
#include <QSettings>
#include <QString>
#include <QMessageBox>

#include <iostream>
#include <ostream>
#include <fstream>
#include <random>

#include <cstdlib>
#include <ctime>

#include "logger.h"
#include "nighsky.h"
#include "threeDPoissonDist.h"
#include "Projection.h"
#include "Mollweide.h"
#include "Orthographic.h"
#include "constants.h"
#include "Grid.h"
#include "Star.h"
#include "CadLib.h"
#include "configDlg.h"
#include "starsDlg.h"
#include "aboutDlg.h"
#include "helpDlg.h"
#include "ecliptic.h"

const char* types[] = {"O", "B", "A", "F", "G", "K", "M"};

/**********************************************************************************************************************************************************************************
 * function  : ctor
 *
 * abstract  : 
 *
 * parameters: 
 *
 * returns   : void
 *
 * written   : GKHuber Apr 2015
 * modified  : GKHuber Nov 2021 - support for adding a second projection, move code to draw grid into the individual projection classes, added help system, added preferences
 *                                clean up GUI
 * modified  : gkhuber Dec 2026 - (1) updated to using C++20 standard    
 *                                (2) switched to using std::random for random number generation
 *                                (3) update configuation dialog, and settings for planetary orbitral characteritics
 ************************************************************************************************************************************************************************************/
nightSky::nightSky(int32_t seed, const std::string& confFile, QWidget *parent) : QMainWindow(parent), m_pStars(nullptr), m_pHelp(nullptr), m_confFile(confFile)
{
    //m_p3Dview = nullptr;


  std::random_device rd;
  std::mt19937       m_gen;

  if (seed != 0xFFFFFFFF)
  {
    m_gen.seed(seed);
  }
  else
  {
    m_gen.seed(rd());
  }

  readSettings();               // read settings from configuration files...
  setupUI();   
  setupActions();
  setupMenu();
  init();

  m_fileName = "";
}



/**********************************************************************************************************************************************************************************
 * function  : dtor
 *
 * abstract  :
 *
 * parameters:
 *
 * returns   : void
 *
 * written   : GKHuber Apr 2015
 ************************************************************************************************************************************************************************************/
nightSky::~nightSky()
{
    if(m_vecStars.size() > 0)
    {
        std::vector<CStar*>::iterator    iter = m_vecStars.begin();
        while(m_vecStars.end() != iter)
        {
            delete (*iter);
            (*iter) = NULL;
            ++iter;
        }

        m_vecStars.erase(m_vecStars.begin(), m_vecStars.end());
    }

    delete m_pGrid;
    delete m_projection;
}


/**********************************************************************************************************************************************************************************
 * function  : setupUI
 *
 * abstract  :
 *
 * parameters:
 *
 * returns   : void
 *
 * written   : GKHuber Apr 2015
 * modified  : GKHuber Nov 2021 - removed display pane making map window full screen, add additional menu items to have display info a modeless dialog.
 ************************************************************************************************************************************************************************************/
void nightSky::setupUI()
{
    if(this->objectName().isEmpty())
        this->setObjectName(QStringLiteral("MainWindow"));

    this->resize(1130, 755);

    QWidget* centralwidget = new QWidget(this);
    centralwidget->setObjectName(QStringLiteral("centralWidget"));
    centralwidget->setGeometry(QRect(0, 0, 1029, 704));
    
    // need to generate a scene
    m_pScene = new QGraphicsScene(this);

    m_canvas = new starView(m_pScene, centralwidget);
    m_canvas->setObjectName(QStringLiteral("m_canvas"));
    m_canvas->setMouseTracking(true);
    m_canvas->setBackgroundBrush(QBrush(Qt::blue));
    m_canvas->setGeometry(QRect(5, 5, 1029, 699));
    m_canvas->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOn);
    m_canvas->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOn);

    this->setCentralWidget(centralwidget);
        
    m_menubar = new QMenuBar(this);
    m_menubar->setObjectName(QStringLiteral("menubar"));
    m_menubar->setGeometry(QRect(0, 0, 1029, 21));
    
    m_statusbar = new QStatusBar(this);
    m_statusbar->setObjectName(QStringLiteral("statusbar"));  
    m_statusbar->setGeometry(QRect(0, 0, 1029, 30));
    
    this->setMenuBar(m_menubar);
    this->setStatusBar(m_statusbar);

    qDebug() << QString("dimension of main window is: %1 by %2").arg(this->width()).arg(this->height());
    qDebug() << QString("dimensions of the central widget is %1 by %2").arg(centralwidget->width()).arg(centralwidget->height());
    qDebug() << QString("dimension of the menu bar is %1 by %2").arg(m_menubar->width()).arg(m_menubar->height());
    qDebug() << QString("dimension of the status bar is %1 by %2").arg(m_statusbar->width()).arg(m_statusbar->height());
    qDebug() << QString("dimension of view is: %1 by %2").arg(m_canvas->width()).arg(m_canvas->height());
}



/**********************************************************************************************************************************************************************************
 * function  : setupMenu
 *
 * abstract  : This function sets up the menu for the application.  It must be called after setupActions() so that the actions have been created.
 *
 * parameters:
 *
 * returns   : void
 *
 * written   : GKHuber Apr 2015
 * modified  : GKHuber Nov 2021 - added action for m_pViewStars, m_pViewPrefs, and m_pViewRedraw
 ************************************************************************************************************************************************************************************/
void nightSky::setupMenu()
{
    QMenu* fileMenu = menuBar()->addMenu("&File");
    fileMenu->addAction(m_pFileOpen);
    fileMenu->addAction(m_pFileNew);
    fileMenu->addAction(m_pFileClose);
    fileMenu->addSeparator();
    fileMenu->addAction(m_pFileSave);
    fileMenu->addAction(m_pFileSaveAs);
    fileMenu->addSeparator();
    fileMenu->addAction(m_pFileExport);
    fileMenu->addSeparator();
    fileMenu->addAction(m_pFileExit);

    QMenu*  viewMenu = menuBar()->addMenu("View");
    viewMenu->addAction(m_pViewZoomIn);
    viewMenu->addAction(m_pViewZoomOut);
    viewMenu->addAction(m_pViewZoomFit);
    viewMenu->addAction(m_pViewCenter);
    viewMenu->addAction(m_pViewRedraw);
    viewMenu->addSeparator();
    viewMenu->addAction(m_pViewStars);
    viewMenu->addAction(m_pView3D);
    viewMenu->addSeparator();
    viewMenu->addAction(m_pViewPrefs);
    
    QMenu*  helpMenu = menuBar()->addMenu("&Help");
    helpMenu->addAction(m_pHelpAbout);
    helpMenu->addSeparator();
    helpMenu->addAction(m_pHelpHelp);
}



/**********************************************************************************************************************************************************************************
 * function  : setupActions
 *
 * abstract  : THis function sets up the actions for when a menu item has been triggered.  In addtion it create the status text as well short-cut keys, if any.  The appropriate 
 *             connections for signals and slots are established.
 *
 * parameters: none
 *
 * returns   : void
 *
 * written   : GKHuber Apr 2015
 * modified  : GKHuber Nov 2021 - added actions to support new features.
 ************************************************************************************************************************************************************************************/
void nightSky::setupActions()
{
    m_pFileOpen = new QAction("&Open", this);
    m_pFileOpen->setShortcuts(QKeySequence::Open);
    m_pFileOpen->setStatusTip("Create a new file");
    connect(m_pFileOpen, SIGNAL(triggered()), this, SLOT(onOpen()));

    m_pFileNew = new QAction("&New", this);
    m_pFileNew->setShortcuts(QKeySequence::New);
    m_pFileNew->setStatusTip("Create a new file");
    connect(m_pFileNew, SIGNAL(triggered()), this, SLOT(onNew()));

    m_pFileClose = new QAction("&Close", this);
    m_pFileClose->setShortcuts(QKeySequence::Close);
    m_pFileClose->setStatusTip("Create a new file");
    connect(m_pFileClose, SIGNAL(triggered()), this, SLOT(onClose()));

    m_pFileSave = new QAction("Save", this);
    m_pFileSave->setShortcuts(QKeySequence::Save);
    m_pFileSave->setStatusTip("Save the current generation");
    connect(m_pFileSave, SIGNAL(triggered()), this, SLOT(onSave()));

    m_pFileSaveAs = new QAction("SaveAs", this);
    m_pFileSaveAs->setShortcuts(QKeySequence::SaveAs);
    m_pFileSaveAs->setStatusTip("Save the current generation, with a new name");
    connect(m_pFileSaveAs, SIGNAL(triggered()), this, SLOT(onSaveAs()));

    m_pFileExport = new QAction("Export", this);
    //m_pFileExport->setShortcuts(QKeySequence::New);
    m_pFileExport->setStatusTip("Export the file to fcw format");
    connect(m_pFileExport, SIGNAL(triggered()), this, SLOT(onExport()));

    m_pView3D = new QAction("View 3D display", this);
    m_pView3D->setStatusTip("View 3D display (skybox view)");
    connect(m_pView3D, SIGNAL(triggered()), this, SLOT(onView3D()));
    
    m_pViewPrefs = new QAction("Preferences", this);
    m_pViewPrefs->setStatusTip("Modify generattion parameters");
    connect(m_pViewPrefs, SIGNAL(triggered()), this, SLOT(onPrefs()));

    m_pViewZoomOut = new QAction("Zoom Out", this);
    m_pViewZoomOut->setStatusTip("Zoom out on star-field");
    connect(m_pViewZoomOut, SIGNAL(triggered()), this, SLOT(onZoomOut()));

    m_pViewZoomIn = new QAction("Zoom In", this);
    m_pViewZoomIn->setStatusTip("Zoom in on star-field");
    connect(m_pViewZoomIn, SIGNAL(triggered()), this, SLOT(onZoomIn()));

    m_pViewZoomFit = new QAction("Zoom to Fit", this);
    m_pViewZoomFit->setStatusTip("Zoom to fit window");
    connect(m_pViewZoomFit, SIGNAL(triggered()), this, SLOT(onZoomFit()));

    m_pViewCenter = new QAction("Center display", this);
    m_pViewCenter->setStatusTip("center the display on the origin");
    connect(m_pViewCenter, SIGNAL(triggered()), this, SLOT(onCenter()));

    m_pViewStars = new QAction("View Stars", this);
    m_pViewStars->setStatusTip("View details on generated stars");
    connect(m_pViewStars, SIGNAL(triggered()), this, SLOT(onViewStars()));

    m_pViewRedraw = new QAction("Redraw map", this);
    m_pViewRedraw->setStatusTip("Redraws the current image");
    connect(m_pViewRedraw, SIGNAL(triggered()), this, SLOT(onViewRedraw()));

    m_pFileExit = new QAction("e&Xit", this);
    m_pFileExit->setShortcuts(QKeySequence::Quit);
    m_pFileExit->setStatusTip("Exits the application");
    connect(m_pFileExit, SIGNAL(triggered()), this, SLOT(onExit()));

    m_pHelpHelp = new QAction("&Help", this);
    m_pHelpHelp->setShortcuts(QKeySequence::HelpContents);
    m_pHelpHelp->setStatusTip("Displays application help");
    connect(m_pHelpHelp, SIGNAL(triggered()), this, SLOT(onHelp()));

    m_pHelpAbout = new QAction("About", this);
    m_pHelpAbout->setStatusTip("Displays about and copyright information");
    connect(m_pHelpAbout, SIGNAL(triggered()), this, SLOT(onAbout()));
}



/**********************************************************************************************************************************************************************************
 * function  : init
 *
 * abstract  : This is called once during construction and any time the parameters change...
 *
 * parameters:
 *
 * returns   : void
 *
 * written   : GKHuber Nov 2021
 ************************************************************************************************************************************************************************************/
void nightSky::init()
{
    // delete existing object, if they exist..
    if (nullptr != m_projection) delete m_projection;
    if (nullptr != m_pGrid) delete m_pGrid;
    if (nullptr != m_pStars) emit clearList();

    m_pScene->clear();

    // rebuild with the current settings....
    switch (m_nProjType)
    {
        case PROJ_MOLLWEIDE:
            m_projection = new CMollweide(m_nProjRadius);
            break;
        case PROJ_ORTHRO:
            m_projection = new COrthographic(m_nProjRadius);
            break;
        default:
             // TODO : handle error of unknow projection type....
            break;
    }

    m_pGrid = new CGrid(180 / m_nLatSpacing, 360 / m_nLonSpacing);
  
    m_pGrid->convert(m_projection);                       // convert the grid, in lat lon, to projection coordinates
    m_projection->drawGrid(m_pGrid, m_pScene);
}



/********************************************************************************************************************** 
 * function  : readSettings
 *
 * abstract  : This reads the saved settings from the registry or init file based on OS.
 *
 * parameters:
 *
 * returns   : void
 *
 * written   : GKHuber Nov 2021
 * modified  : Dec 2026 (gkhuber) added check to see if configuration was read from a file, if so we skip reading from 
 *                                a default location.
 *********************************************************************************************************************/
void nightSky::readSettings()
{
  if (m_confFile.empty())
  {
    QSettings   settings("Anzus", "Night Sky");

    m_displayGrid = settings.value("display/showGrid", true).toBool();
    m_nLatSpacing = settings.value("display/latitudeSpacing", 15).toInt();
    m_nLonSpacing = settings.value("display/longitudeSpacing", 30).toInt();
    m_nProjType = settings.value("display/ProjectionType", 1).toInt();
    m_nProjRadius = settings.value("display/ProjectionRadius", 400).toInt();
    m_fDensity = settings.value("simulation/StellarDensity", 0.130262f).toFloat();
    m_fRadius = settings.value("simulation/SimulationRadius", 10.0).toFloat();
    m_fMinSep = settings.value("simulation/MinSeparation", 5.61184).toFloat();
    m_semiMajor = settings.value("planetary/semiMajor", 1.0).toFloat();
    m_eccentricty = settings.value("planetary/eccentricity", 0.0167).toFloat();
    m_inclination = settings.value("planetary/inclination", 1.578690).toFloat();
    m_lonAscNode = settings.value("planetary/lonAscendingNode", 348.73936).toFloat();
    m_argPeriapsis = settings.value("planetary/argPeriapsis", 102.9).toFloat();
    m_obliquity = settings.value("planetary/obliquity", 23.43577).toFloat();
  } 
  else
  {
    readConfigFile();
  }
}



/**********************************************************************************************************************
 * function  : readConfigFile
 *
 * abstract  : This reads a custom configuration file  The custom configuation file is written in JSON.
 *
 * parameters:
 *
 * returns   : void
 *
 * written   : Dec 2026 (gkhuber)
 *********************************************************************************************************************/
void nightSky::readConfigFile()
{
  // TODO : create this
}




/**********************************************************************************************************************
 * function  : writeSetting
 *
 * abstract  : This writes the current setting to the registryor init file based on OS.
 *
 * parameters:
 *
 * returns   : void
 *
 * written   : GKHuber Nov 2021
 * modified  : Dec 2026 (gkhuber) modified to check to see if the configuration was read in from a file and not 
 *                                over -write the configuration if it was.
 *********************************************************************************************************************/
void nightSky::writeSettings()
{
  if (m_confFile.empty())
  {
    QSettings settings("Anzus", "Night Sky");

    settings.setValue("display/showGrid", m_displayGrid);
    settings.setValue("display/latitudeSpacing", m_nLatSpacing);
    settings.setValue("display/longitudeSpacing", m_nLonSpacing);
    settings.setValue("display/ProjectionType", m_nProjType);
    settings.setValue("display/ProjectionRadius", m_nProjRadius);
    settings.setValue("simulation/StellarDensity", m_fDensity);
    settings.setValue("simulation/SimulationRadius", m_fRadius);
    settings.setValue("simulation/MinSeparation", m_fMinSep);
    settings.setValue("planetary/semiMajor", m_semiMajor);
    settings.setValue("planetary/eccentricity",m_eccentricty);
    settings.setValue("planetary/inclination", m_inclination);
    settings.setValue("planetary/lonAscendingNode", m_lonAscNode);
    settings.setValue("planetary/argPeriapsis", m_argPeriapsis);
    settings.setValue("planetary/obliquity", m_obliquity);
  }
  else if (m_bConfigDirty)
  {
    writeConfigFile();
  }
}



/**********************************************************************************************************************
 * function  : writeConfigFile
 *
 * abstract  : This writes a custom configuration file.  This funcion is only called if an alternative configuration is
 *             being used (i.e. passed in on the command line) and the configuration has been changed via to config
 8             dialog.  The custom configuation file is written in JSON.
 *
 * parameters:
 *
 * returns   : void
 *
 * written   : Dec 2026 (gkhuber)
 *********************************************************************************************************************/
void nightSky::writeConfigFile()
{
  // TODO : wite this 
}



/**********************************************************************************************************************************************************************************
 * function  : resizeEvent
 *
 * abstract  :
 *
 * parameters:
 *
 * returns   : void
 *
 * written   : GKHuber Apr 2015
 * modified  : GKHuber Nov 2021 - removed references to the lower pane as it is not being used anymore
 ************************************************************************************************************************************************************************************/
void nightSky::resizeEvent(QResizeEvent* event)
{
    int  width = event->size().width();
    int  heigth = event->size().height();

    // Let the main window do its thing.
    QMainWindow::resizeEvent(event);
 
    // resize the 2D display...
    m_canvas->setGeometry(QRect(5, 5, width-10, heigth-10));
}



 /**********************************************************************************************************************************************************************************
  * function  : initInterface
  *
  * abstract  : this function clears all the GUI elements and associated data structures in prepraration for a new generation
  *
  * parameters:
  *
  * returns   : void
  *
  * written   : GKHuber Apr 2015
  * modified  : GKHuber Nov 2021 - added actions to support new features.
  ************************************************************************************************************************************************************************************/
void nightSky::initInterface()
{
    m_pScene->clear();                              // clear the 2D display
    m_projection->drawGrid(m_pGrid, m_pScene);      // redraw the grid
    emit clearList();
    
    // clear the generated vector of stars
    if(m_vecStars.size() > 0)
    {
        std::vector<CStar*>::iterator    iter = m_vecStars.begin();
        while(m_vecStars.end() != iter)
        {
            delete (*iter);
            (*iter) = NULL;
            ++iter;
        }

        m_vecStars.erase(m_vecStars.begin(), m_vecStars.end());
    }

    m_bDirty = false;
}



/**********************************************************************************************************************************************************************************
 * function  : checkSave
 *
 * abstract  :
 *
 * parameters:
 *
 * returns   : void
 *
 * written   : GKHuber Apr 2015
 ************************************************************************************************************************************************************************************/
int nightSky::checkSave()
{
    QMessageBox msgBox;
    
    msgBox.setText("The document has been modified.");
    msgBox.setInformativeText("Do you want to save your changes?");
    msgBox.setStandardButtons(QMessageBox::Save | QMessageBox::Discard | QMessageBox::Cancel);
    msgBox.setDefaultButton(QMessageBox::Save);
    
    return msgBox.exec();
}



/**********************************************************************************************************************************************************************************
 * function  : onOpen
 *
 * abstract  : This function opens a pre-existing data file.  The file consists of a header (struct hdr) and an array of star records (struct star).  The data form is binary.
 *
 * parameters: void
 *
 * returns   : void
 *
 * written   : GKHuber Dec 2021
 ************************************************************************************************************************************************************************************/
void nightSky::onOpen()
{
    QString filters = "data files (*.sky *.dat);;text files (*.csv *.txt);;all files (*.*)";

    if(m_bDirty)
    {
        // save if requested
        int action = checkSave();
        if(QMessageBox::Save == action)
            onSave();
        
        if(QMessageBox::Cancel == action)
            return;

        // clean up from the last generation run
        initInterface();
    }

    // get the file name
    m_fileName = QFileDialog::getOpenFileName(this, "select file to open", "./", filters);

    std::ifstream rfile;
    rfile.exceptions(std::ios::failbit | std::ios::badbit);           // set out stream to throw exceptiosn on errors.
    try
    {
        rfile.open(m_fileName.toStdString(), std::ios::in | std::ios::binary);
        
        struct hdr   header = { 0 };

        rfile.read((char*)&header, sizeof(struct hdr));

        if (0 == strncmp("nsky", header.hdr_id, ID_LEN))         // check out magic  number ...
        {
            uint8_t version = (0x1 << 4) | ((0x3 << 4) >> 4);    // supported version is currently 1.3
            if (header.hdr_id[4] == version)
            {
                int cntStars = header.hdr_cntStars;
                int offset = header.hdr_offsetRcd;

                if (offset != rfile.tellg())                      // stream pointer not at first record
                {
                    rfile.seekg(0);                               // move to beginning of stream
                    rfile.seekg(offset, std::ios::beg);           // more to records stat
                }

                // populate all views.
                populateList();
                drawStarField();
            }
            else
            {
                // TODO : deal with wrong version of file 
            }

            rfile.close();
        }
        else
        {
            // TODO : we do not have a data file

        }
    }
    catch(std::ifstream::failure exc)
    {
      CLogger::getInstance()->outMsg(0, CLogger::level::ERR, "error opening/reading file");
    }
    catch (std::bad_alloc exc)
    {
      CLogger::getInstance()->outMsg(0, CLogger::level::ERR, "memory allocation error");
    }
}



/**********************************************************************************************************************************************************************************
 * function  : onNew
 *
 * abstract  :
 *
 * parameters:
 *
 * returns   : void
 *
 * written   : GKHuber Apr 2015
 * modified  : Dec 2026 (gkhuber) removed reference to 'clearStarLocs() as it is not longer needed.  Using a 3D poisson
 *             distribution takes care of ensuring stars are not to close.
 ************************************************************************************************************************************************************************************/
void nightSky::onNew()
{
    if(m_bDirty)
    {
        // save if requested
        int action = checkSave();
        if(QMessageBox::Save == action)
            onSave();
        
        if(QMessageBox::Cancel == action)
            return;

        initInterface();        // clean up from the last generation run
    }
 
    genStarLocs();              // generate a new vector of starts
        
    populateList();             // populate all views.
    drawStarField();

    m_bDirty = true;
}



/**********************************************************************************************************************
 * function  : onClose
 *
 * abstract  :
 *
 * parameters:
 *
 * returns   : void
 *
 * written   : GKHuber Apr 2015
 *********************************************************************************************************************/
void nightSky::onClose()
{
    if(m_bDirty)
    {
        // save if requested
        int action = checkSave();
        if(QMessageBox::Save == action)
            onSave();
        
        if(QMessageBox::Cancel == action)
            return;

        initInterface();        // clean up from the last generation run
    }
}


/***********************************************************************************************************************
 * function  : onSave
 *
 * abstract  : save the current star data in a file on the hard-drive.  This file is in binary format, and it consists 
 *             of a header (see struct hdr) and then an array of star records (see struct star).
 *
 * parameters: void
 *
 * returns   : void
 *
 * written   : GKHuber Dec 2021
 **********************************************************************************************************************/
void nightSky::onSave()
{
    int    ndx = 1;

    if(m_vecStars.size() > 0)                 // if we don't have star data alert user and dump out of function...
    {
        if(m_fileName == "")                  // if we don't have a file path get one ....
        {
            QString filters = "data files (*.sky *.dat);;all files (*.*)";
            
            m_fileName = QFileDialog::getSaveFileName(this, "nightSky -- Save file name", "./", filters);
        }

        qDebug() << QString("file path is: %1").arg(m_fileName);

        std::ofstream   ofile;
        ofile.exceptions(std::ios::failbit | std::ios::badbit);
        try
        {
            int ndx = 1;
            ofile.open(m_fileName.toStdString(), std::ios::out | std::ios::binary);

            // write out the header
            struct hdr  header;
            memcpy(header.hdr_id, "nsky", 4);
            header.hdr_id[4] = (MAJOR << 4) | ((MINOR << 4) >> 4);
            header.hdr_id[5] = (testVal == (htons(testVal)) ? ENDIAN_B : ENDIAN_L);
            header.hdr_display = this->getProjType();
            header.hdr_cbRecord = sizeof(struct star);
            header.hdr_cntStars = (uint32_t)(m_vecStars.size());
            header.hdr_offsetRcd = (uint32_t)sizeof(struct hdr);

            ofile.write((char*)&header, sizeof(struct hdr));

            std::vector<CStar*>::iterator            iter = m_vecStars.begin();

            while (m_vecStars.end() != iter)                       // write one record per star
            {
                (*iter)->serialize(ndx, &ofile);
                ++iter;
                ++ndx;
            }

            ofile.close();
            m_bDirty = false;
        }
        catch (std::ofstream::failure exc)
        {
            qDebug() << QString("Uname to open %1").arg(m_fileName);
        }
    }
    else
    {
        QMessageBox::warning(this, "warning: nightSky", "no star data to save\nGenerate a star field first", QMessageBox::Ok);
    }
}




 /*********************************************************************************************************************
  * function  : onSaveAs
  *
  * abstract  : all onSaveAs needs to do is insure that we are using a new file name. by resetting m_fileName to an 
  *             empty string, we are insure that onSave asks for a name.
  *
  * parameters:
  *
  * returns   : void
  *
  * written   : GKHuber Apr 2015
  ********************************************************************************************************************/
void nightSky::onSaveAs()
{
    if(m_fileName != "")
    {
        m_fileName = "";
    }

    onSave();
}



 /*********************************************************************************************************************
  * function  : :onExport
  *
  * abstract  : export the data in DXF (drawing exchange format) file scale factor 10 is used for brightest stars 
  *             (observed luminosity, 1 is used for lowest stars)
  *
  * parameters:
  *
  * returns   : void
  *
  * written   : GKHuber Apr 2015
  * modified  : GKHuber Nov 2021 - changed star shape from rhombus' to circles, also modified scaling with luminosity
  ********************************************************************************************************************/
void nightSky::onExport()
{
    BOOL             result = TRUE;
    const char* path = R"(D:\GNUHome\Projects\GamingAids\done\nightSky\x64\Debug\CadIO.dll)";
    CDxfFileWrite    dxffile(path);                // TODO : pass in location of library, not hard code into constructor....

    QString filters = "data exchange files (*.dxf);;CC2 files (*.fcw);;all files (*.*)";
    QString exportName = QFileDialog::getSaveFileName(this, "nightSky -- Export file name", "./", filters);

    if (exportName == "")
    {
      m_statusbar->showMessage(QString("export operation cancelled by user"));
      return;
    }


    if (dxffile.Create(const_cast<char*>(exportName.toStdString().c_str())))
    {
      // (1) create the header section
      dxffile.BeginSection(SEC_HEADER);
      dxffile.EndSection();

      // (2) create the tables section....
      dxffile.BeginSection(SEC_TABLES);                                 // open tables section....
      DXFSTYLE tstyle;
      DXFLTYPE ltype;

      dxffile.BeginTableType(TAB_LTYPE);                                      // LTYPE table type (line type)
      ZeroMemory(&ltype, sizeof(ltype));                                          // Solid line.
      strncpy(ltype.Name, "Continuous", strlen("Continuous"));                    // TODO : figure out how to change color
      strncpy(ltype.DescriptiveText, "Solid Line", strlen("Solid Line"));
      dxffile.AddLinetype(&ltype);
      dxffile.EndTableType();                                                 // close LTYPE table type 

      result &= dxffile.BeginTableType(TAB_LAYER);                            // LAYER table type  
      result &= dxffile.AddLayer(const_cast<char*>("Grid"), 5, const_cast<char*>("Continuous"));
      result &= dxffile.AddLayer(const_cast<char*>("Stars_1"), 5, const_cast<char*>("Continuous"));                     // luminosity < 0.001   {0, 0.001}
      result &= dxffile.AddLayer(const_cast<char*>("Stars_2"), 5, const_cast<char*>("Continuous"));                     // luminosity < 0.01    {0.001, 0.010}
      result &= dxffile.AddLayer(const_cast<char*>("Stars_3"), 5, const_cast<char*>("Continuous"));                     // luminosity < 0.10    {0.010, 0.100 }
      result &= dxffile.AddLayer(const_cast<char*>("Stars_4"), 5, const_cast<char*>("Continuous"));                     // luminosity < 1.00    { 0.100, 1.00 }
      result &= dxffile.AddLayer(const_cast<char*>("Stars_5"), 5, const_cast<char*>("Continuous"));                     // luminosity < 10.0    { 1.00, 10.0 }
      result &= dxffile.AddLayer(const_cast<char*>("Stars_6"), 5, const_cast<char*>("Continuous"));                     // luminosity < 100.0   {10.0,100.0}
      result &= dxffile.AddLayer(const_cast<char*>("Stars_7"), 5, const_cast<char*>("Continuous"));                     // luminosity < 1000.0  {100.0,1000.0}
      result &= dxffile.AddLayer(const_cast<char*>("Stars_8"), 5, const_cast<char*>("Continuous"));                     // luminosity > 1000.0  {1000.0,100000}
      result &= dxffile.AddLayer(const_cast<char*>("Dust"), 5, const_cast<char*>("Continuous"));
      result &= dxffile.AddLayer(const_cast<char*>("Constallations"), 5, const_cast<char*>("Continuous"));
      result &= dxffile.EndTableType();                                       // close LAYER table type  

      dxffile.BeginTableType(TAB_STYLE);                                      // STYLE table type 
      ZeroMemory(&tstyle, sizeof(tstyle));
      //tstyle.Name = "Style1";
      strncpy(tstyle.Name, "Style1", 512);
      //tstyle.PrimaryFontFilename = "TIMES.TTF";
      strncpy(tstyle.PrimaryFontFilename, "TIMES.TTF", 512);
      tstyle.Height = 0.3;
      tstyle.WidthFactor = 1;
      dxffile.AddTextStyle(&tstyle);
      dxffile.EndTableType();                                                 // close STYLE table type 

      dxffile.BeginTableType(TAB_DIMSTYLE);                                   // DIMSTYLE table type 

      dxffile.EndTableType();                                                 // close DIMSTYLE table type  
      dxffile.EndSection();                                               // close TABLES section  

      // (3) create the entities section....
      dxffile.BeginSection(SEC_ENTITIES);                                 // Entities Section  

      dxffile.SetCurrentLayer(const_cast<char*>("Grid"));                                    // adding the grid to the map
      dxffile.SetCurrentColor(251);                                       // set color to light gray.
       m_projection->drawGrid(m_pGrid, &dxffile);

      dxffile.SetCurrentColor(255);                                       // set color to black
      dxffile.SetCurrentTextStyle(const_cast<char*>("Style1"));
      
      char      msg[MSG_LEN];
      struct _lumInterval
      {
          double   min;
          double   max;
      } lumInt[] = { {0, 0.001}, {0.001, 0.010}, {0.010, 0.100 }, { 0.100, 1.00 }, { 1.00, 10.0 }, {10.0,100.0}, {100.0,1000.0}, {1000.0,100000} };

      REALPOINT center = {0,0};
      double      radius = 10.0;


      for (int32_t ndx = 0; ndx < LUM_BINS; ndx++)
      {
          memset((void*)msg, '\0', MSG_LEN);
          sprintf(msg, "Luminosity: %3.2f - %3.2f", lumInt[ndx].min, lumInt[ndx].max);
          dxffile.Circle(center.x, center.y + VERT_SPACING * ndx, radius* scale[ndx]);
          dxffile.Text(msg, center.x + TEXT_HOFFSET, center.y+ VERT_SPACING *ndx - TEXT_VOFFSET, TEXT_HEIGHT);
      }

      dxffile.SetCurrentLayer(const_cast<char*>("Stars"));
      dxffile.SetCurrentColor(2);

      std::vector<CStar*>::iterator      iter = m_vecStars.begin();
      int cntStars = m_vecStars.size();
      int cnt = 1;
      while(m_vecStars.end() != iter)
      {
          if(cntStars > 300)
          {
              if((cnt != 0) && (cnt % 200))
              {
                  QString strStatus = QString("exporting %1 / %2 stars (%3 %)").arg(cnt).arg(cntStars). arg((100*(cnt))/cntStars);
                  m_statusbar->showMessage(strStatus);
              }
          }
    
          // output based on brightness 0 - 16 stars_1 through stars_5
          if ((*iter)->lum() <= 0.001)
              dxffile.SetCurrentLayer(const_cast<char*>("stars_1"));
          else if ((*iter)->lum() <= 0.01)
              dxffile.SetCurrentLayer(const_cast<char*>("stars_2"));
          else if ((*iter)->lum() <= 0.1)
              dxffile.SetCurrentLayer(const_cast<char*>("stars_3"));
          else if ((*iter)->lum() <= 1.00)
              dxffile.SetCurrentLayer(const_cast<char*>("stars_4"));
          else if ((*iter)->lum() <= 10.00)
              dxffile.SetCurrentLayer(const_cast<char*>("stars_5"));
          else if ((*iter)->lum() <= 100)
              dxffile.SetCurrentLayer(const_cast<char*>("stars_6"));
          else if ((*iter)->lum() <= 1000)
              dxffile.SetCurrentLayer(const_cast<char*>("stars_7"));
          else
              dxffile.SetCurrentLayer(const_cast<char*>("stars_8"));


          (*iter)->draw(m_projection, &dxffile);

          ++iter;
          ++cnt;
      }
      dxffile.EndSection();                                    // close ENTITIES section ----------------------------------
      dxffile.Close();

      m_statusbar->showMessage(QString("finished exporting star map to %1").arg(exportName));

    }
    else
    {
      QString errMsg(QString("failed to create export file, error: %1").arg("?"));

      QMessageBox::warning(this, "Export error", errMsg);
      m_statusbar->showMessage(errMsg);


    }
}


/**********************************************************************************************************************
 * function  : onExit
 *
 * abstract  : 
 *
 * parameters:
 *
 * returns   : void
 *
 * written   : GKHuber Apr 2015
 *********************************************************************************************************************/
void nightSky::onExit()
{
    qDebug() << "in onExit\n";

    if (nullptr != m_pStars)
    {
        m_pStars->hide();
        m_pStars->close();
        delete m_pStars;
    }

    if (nullptr != m_pHelp)
    {
        m_pHelp->hide();
        m_pHelp->close();
        delete m_pHelp;
    }

    QApplication::exit();
}



/**********************************************************************************************************************
 * function  : closeEvent
 *
 * abstract  : 
 *
 * parameters:
 *
 * returns   : void
 *
 * written   : GKHuber Nov 2021
**********************************************************************************************************************/
void nightSky::closeEvent(QCloseEvent* evt)
{
    if (nullptr != m_pStars)
    {
        m_pStars->hide();
        m_pStars->close();
        delete m_pStars;
    }

    if (nullptr != m_pHelp)
    {
        m_pHelp->hide();
        m_pHelp->close();
        delete m_pHelp;
    }

    evt->accept();
}



/**********************************************************************************************************************
 * function  : onPerfs
 *
 * abstract  :
 *
 * parameters:
 *
 * returns   : void
 *
 * written   : GKHuber Nov 2021
 * modified  : Dec 2026 (gkhuber) added code to get and save orbital data
 *********************************************************************************************************************/
void nightSky::onPrefs()
{
    configDlg   dlg(this);

    dlg.show();
    int nRet = dlg.exec();
    if (QDialog::Accepted == nRet)
    {
        m_displayGrid = dlg.showGrid();
        m_nLatSpacing = dlg.latStep();
        m_nLonSpacing = dlg.lonStep();
        m_nProjType = dlg.projType();
        m_nProjRadius = dlg.projRadius();
        m_fDensity = dlg.density();
        m_fRadius = dlg.radius();
        m_fMinSep = dlg.minSep();
        m_semiMajor = dlg.semimajor();
        m_eccentricty = dlg.eccen();
        m_inclination = dlg.inc();
        m_lonAscNode = dlg.raan();
        m_argPeriapsis = dlg.argPerapsis();
        m_obliquity = dlg.obliquity();

        writeSettings();             // update settings
        init();                      // update graphic components
        if (m_vecStars.size() > 0)
            onViewRedraw();
    }
}


/**********************************************************************************************************************
 * function  : onZoomOut
 *
 * abstract  :
 *
 * parameters:
 *
 * returns   : void
 *
 * written   : GKHuber Apr 2015
 *********************************************************************************************************************/
void nightSky::onZoomOut()
{
    if(NULL != m_canvas)
        m_canvas->scale(0.5, 0.5);
}



/**********************************************************************************************************************
 * function  : onZoomIn
 *
 * abstract  :
 *
 * parameters:
 *
 * returns   : void
 *
 * written   : GKHuber Apr 2015
 *********************************************************************************************************************/
void nightSky::onZoomIn()
{
    if(NULL != m_canvas)
        m_canvas->scale(2.0, 2.0);
}

/**********************************************************************************************************************
 * function  : onZoomFit
 *
 * abstract  :
 *
 * parameters:
 *
 * returns   : void
 *
 * written   : GKHuber Jan 2026
 *********************************************************************************************************************/
void nightSky::onZoomFit()
{
  m_canvas->fitInView(m_canvas->scene()->sceneRect(), Qt::KeepAspectRatio);
}

/**********************************************************************************************************************
 * function  : onCenter
 *
 * abstract  :
 *
 * parameters:
 *
 * returns   : void
 *
 * written   : GKHuber Jan 2026
 *********************************************************************************************************************/
void nightSky::onCenter()
{
  m_canvas->centerOn(QPointF(0.0, 0.0));
}

/**********************************************************************************************************************
 * function  : onViewRedraw
 *
 * abstract  : This function forces a redraw of the scene - this is useful after changing the map projection
 *
 * parameters:
 *
 * returns   : void
 *
 * written   : GKHuber Nov 2021
 *********************************************************************************************************************/
void nightSky::onViewRedraw()
{
    if (m_vecStars.size() > 0)
    {
        m_pScene->clear();                              // clear the 2D display
        m_projection->drawGrid(m_pGrid, m_pScene);      // redraw the grid
        drawStarField();
    }

}


/**********************************************************************************************************************
 * function  : onViewStars
 *
 * abstract  :
 *
 * parameters:
 *
 * returns   : void
 *
 * written   : GKHuber Nov 2021
 *********************************************************************************************************************/
void nightSky::onViewStars()
{
    if (nullptr == m_pStars)
    {
        m_pStars = new(std::nothrow) starsDlg(this);
        connect(this, &nightSky::updateList, m_pStars, &starsDlg::onUpdateList);
        connect(this, &nightSky::clearList, m_pStars, &starsDlg::onClearList);
    }

    m_pStars->show();
    m_pStars->raise();
    m_pStars->activateWindow();

    qDebug() << "in onViewStars";

}



/**********************************************************************************************************************
 * function  : onView3D
 *
 * abstract  :
 *
 * parameters:
 *
 * returns   : void
 *
 * written   : GKHuber Apr 2015
 *********************************************************************************************************************/
void nightSky::onView3D()
{
    qDebug() << "in onView3D";
}



 /*********************************************************************************************************************
  * function  : genStarProps
  *
  * abstract  : converts a star location (x,y,z) from 3D-poisson sampling into an actual star.  We calculate the 
  *             following properties
  *               (1) lat and lon in degrees
  *               (2) star mass - see table below.
  *               (3) radius r = M^{0.5} if M \ge M_{sol}, r = M^{0.8} if M \lt M_{sol}
  *               (4) luminosity = R^2T^4
  * 
  *             the frequencies come from https://www.youtube.com/watch?v=hG1of0MroM8.  The assumption is made that the
  *             stellar density is approximately 0.004 stars/ly*3 or with 1 parsec = 3.26 ly) we have approximately
  *             0.1386 stars/pc^3.  This implies that the average distance between stars is 1.25 parsec's or 4 ly.
  * 
  * Stellar distribution:
  *  class |  frequency |   mass, (solar masses) |   temperature, kelvin |  color  | 100,000        
  *    O   |  0.00003%  |      \ge 16            |   \ge 30,000          |  9BB0FF |     0.03
  *    B   |  0.13%     |      2.10 - 16         |   10,000 - 30,000     |  AABFFF |   130
  *    A   |  0.6%      |      1.40 - 2.10       |   7,500  - 10,000     |  CAD7FF |   600
  *    F   |  3%        |      1.04 - 1.40       |   6,000  -  7,500     |  F8F7FF |  3000
  *    G   |  7.6%      |      0.80 - 1.04       |   5,200  -  6,000     |  FFF4EA |  7600
  *    K   |  12.1%     |      0.45 - 0.80       |   3,700  -  5,200     |  FFD2A1 | 12100 
  *    M   |  76.45%    |      0.08 - 0.45       |   2,400  -  3,700     |  FFCC6F | 76500
  * 
  * in code the probably of 'O' type stars slightly elevated so there is a chance of them occuring.
  *
  * returns   : void
  *
  * written   : GKHuber Apr 2015
  * modifies  : Dec 2026 (gkhuber) renamed from onDispLum to genStarProps, used to convert a star location in to the 
  *             actual properties for the star.
  ********************************************************************************************************************/
void nightSky::genStarProps(CStar* pstar)
{
  std::uniform_real_distribution<double_t> udist(0.0, 1.0);

  struct stellarDist
  {
    double_t pct;
    char     HZtype;
    double_t minMass;
    double_t maxMass;
    double_t minTemp;
    double_t maxTemp;
  };
  struct stellarDist dist[7] = { {0.0002, 'O', 16  , 99  , 30000, 52000},
                                 {0.0013, 'B', 2.10, 16  , 10000, 30000},
                                 {0.0055, 'A', 1.40, 2.10,  7500, 10000},
                                 {0.0300, 'F', 1.04, 1.40,  6000,  7500},
                                 {0.0760, 'G', 0.80, 1.04,  5200,  6000},
                                 {0.1210, 'K', 0.45, 0.80,  3700,  5200},
                                 {0.7645, 'M', 0.08, 0.45, 2400,  3700}};

    // (1) determine the class of the star
    std::vector<double_t> freqs;
    for (auto c : dist) freqs.push_back(c.pct);
    std::discrete_distribution<size_t> classDist(freqs.begin(), freqs.end());
    
    auto idx = classDist(m_gen);
    pstar->type(idx);

    struct stellarDist type = dist[idx];

    // (2) convert x,y,z -> lat, lon
    double_t radius = std::sqrt(pstar->X() * pstar->X() + pstar->Y() * pstar->Y() + pstar->Z() * pstar->Z());
                                         
    pstar->dist(radius);                                           // set distance from from primary
    double_t colatitude = std::acos(pstar->Z()/radius);            // polar angle in range [0, \pi]
    pstar->lat(PI/2 - colatitude);                                 // polar angle in range [\pi/2, -\pi/2]
    pstar->lon(std::atan2(pstar->Y(), pstar->X()));                // calc azmuthal angle


    std::uniform_real_distribution<double_t> pctDist(0, 1);
    // (2) generate mass
    double_t minMass = type.minMass;
    double_t maxMass = type.maxMass;
    pstar->mass(minMass + (maxMass - minMass) * pctDist(m_gen));

    // (3) generate radius                  radius r = M^{0.57} if M \ge 1.5*M_{sol}, r = M^{0.8} if M \lt 1.5M_{sol}
    pstar->radius(pstar->mass() <= 1.5 ? std::pow(pstar->mass(), 0.8) : std::pow(pstar->mass(), 0.57));

    // (4) generate temperature              kelvin degrees, T_sol = ~5777
    double_t minTemp = type.minTemp;
    double_t maxTemp = type.maxTemp;
    pstar->temp(minTemp + (maxTemp - minTemp) * pctDist(m_gen));

    // (4) generate luminosity                               luminosity L = R^2T^4  all quanities relative to sol values
    pstar->lum(pstar->radius()* pstar->radius()* std::pow((pstar->temp()/TSOL), 4));


    // (5) generate effective luminosity                     apply inverse square law
    double_t  distFactor = pstar->dist() / m_nProjRadius;
    pstar->effLum(pstar->lum() / (distFactor * distFactor));

 
}




/**********************************************************************************************************************
 * function  : onHelp
 *
 * abstract  :
 *
 * parameters:
 *
 * returns   : void
 *
 * written   : GKHuber Nov 2021
 *********************************************************************************************************************/
void nightSky::onHelp()
{
    if (nullptr == m_pHelp)
    {
        m_pHelp = new(std::nothrow) helpDlg(this);
    }

    m_pHelp->show();
    m_pHelp->raise();
    m_pHelp->activateWindow();

}


/**********************************************************************************************************************
 * function  : onAbout
 *
 * abstract  :
 *
 * parameters:
 *
 * returns   : void
 *
 * written   : GKHuber Nov 2021
 *********************************************************************************************************************/
void nightSky::onAbout()
{
    aboutDlg dlg(this);
    dlg.exec();
}




 /*********************************************************************************************************************
  * function  : genStarLocs
  *
  * abstract  : we use the estimate of 0.130262 star per cubic parsec (3.26 cubic light years)
  *
  * parameters:
  *
  * returns   : void
  *
  * written   : GKHuber Apr 2015
  * modified  : gkhuber( Dec 2026) changed generation method to a 3D Poisson sampling method
  ********************************************************************************************************************/
void nightSky::genStarLocs()
{
  double_t    simRadius = m_fRadius;                                                  // simulation radius in parsecs
  double_t    simVolume = 4 * PI * simRadius * simRadius * simRadius / 3;             // simulation volume cu parsecs
  double_t    stellarDensity = 0.130262;                                              // stars per cu parsecs
  double_t    cntStars = m_fDensity * simVolume;                                      // number of stars we want
  double_t    minDistance = 5.61184;                 // 3.26;                         // want 16.16 cells per dimension

  threeDPoissonDist dist(simRadius, minDistance, std::floor(cntStars), m_gen, this);  // generate the distribution of points
  std::vector<point3d> locs = dist.getPoints();

  if (locs.size() > 0)
  {
    uint32_t cnt = 0;
    for (point3d pt : locs)
    {
      double_t dist2 = (simRadius * PC2LY) * (simRadius * PC2LY);                // simulation radius squared in ly^2

      if (pt.x * pt.x + pt.y * pt.y + pt.z * pt.z < dist2)                       // cull points outside of sphere
      {
        CStar* pTemp = new CStar(pt.x, pt.y, pt.z);
        genStarProps(pTemp);
        m_vecStars.push_back(pTemp);                                             //  push onto vector of stars
      }

      if ((cnt != 0) && (cnt % 300 == 0))
      {
        QString msg = QString("calculating properties of %1/%2 stars (%3 percent)").arg(cnt).arg(locs.size()).arg(100 * cnt / locs.size());
        m_statusbar->showMessage(msg);
        QEventLoop   evtLoop(this);
        evtLoop.processEvents(QEventLoop::ExcludeUserInputEvents);              // let any queued events be processed

        CLogger::getInstance()->outMsg(0, CLogger::level::DEBUG, msg.toStdString().c_str());
      }

      cnt++;
    }
  }
}



/**********************************************************************************************************************************************************************************
 * function  : updateList
 *
 * abstract  : Lets the star display dialog know that it needs to update it's list
 *
 * parameters: void
 *
 * returns   : void
 *
 * written   : GKHuber Nov 2021
 ************************************************************************************************************************************************************************************/
void nightSky::populateList()
{
    emit updateList();
}



/**********************************************************************************************************************************************************************************
 * function  : drawStarField
 *
 * abstract  :
 *
 * parameters:
 *
 * returns   : void
 *
 * written   : GKHuber Apr 2015
 ************************************************************************************************************************************************************************************/
void nightSky::drawStarField()
{
    int cnt = 1;
    int cntStars = m_vecStars.size();
    std::vector<CStar*>::iterator    iter = m_vecStars.begin();

    while(m_vecStars.end() != iter)
    {
        float  lat = (*iter)->lat();
        float  lon = (*iter)->lon();

        if(cntStars > 300)
        {
            if((cnt != 0) && (cnt % 200))
            {
                QString strStatus = QString("calculating projection coordinates %1 / %2 stars (%3 %)").arg(cnt).arg(cntStars). arg((100*(cnt))/cntStars);
                CLogger::getInstance()->outMsg(0, CLogger::level::DEBUG, "%s", strStatus.toStdString().c_str());
                m_statusbar->showMessage(strStatus);
                QEventLoop   evtLoop(this);
                evtLoop.processEvents(QEventLoop::ExcludeUserInputEvents);           // let any queued events be processed
            }
        }

        CStar  star = *(*iter);

        (*iter)->draw(m_projection, m_pScene);
        ++iter;
        ++cnt;
    }
  
    // values entered in degrees, convert to radians
     ecliptic e(m_semiMajor, m_eccentricty, m_lonAscNode * DEG2RAD, m_inclination * DEG2RAD, m_argPeriapsis*DEG2RAD, m_obliquity*DEG2RAD, m_nProjRadius);
    e.draw(m_projection, m_pScene);

    m_statusbar->showMessage(QString("done drawing star map"));
}
