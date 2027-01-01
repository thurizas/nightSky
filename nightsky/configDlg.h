#pragma once

/************************************************************************************************************
 * class   : configDlg
 *
 * Abstract: The class implements a configuration dialog.  THe dialog allows for the setting of various 
 *           parameters controlling the display, the simulation and properties about the orbit of the plant
 *           that is observing the night sky
 *
 * inherits: QDialog
 *
 * Funcions:
 *
 * Written : Dec 2021 (gkhuber)
 *           Dec 2026 (gkhuber) add field for entering the orbital parameters of the observing planet
 ***********************************************************************************************************/


#include <QDialog>
#include <QPushButton>
#include <QCheckBox>
#include <QComboBox>
#include <QLineEdit>
#include <QLabel>



class configDlg : public QDialog
{
  Q_OBJECT

public:
  configDlg(QWidget* p);
  ~configDlg();

  bool showGrid() { return m_bShowGrid; }
  int  latStep() { return m_nLatStep; }
  int  lonStep() { return m_nLonStep; }
  int  projType() { return m_nProj; }
  int  projRadius() { return m_nProjRadius; }
  float radius() { return m_fRadius; }
  float density() { return m_fDensity; }
  float minSep() { return m_fMinSep; }
  uint32_t cntStars() { return  m_cntStars;}
  float_t semimajor() { return m_semimajor; }
  float_t eccen() { return m_eccentricity; }
  float_t inc() { return m_inc; }
  float_t raan() { return m_raan; }          
  float_t argPerapsis() { return m_argperiapsis; } 
  float_t obliquity() { return m_obliquity; }




private slots:
    void onGridChecked();
    void calcNbrStar();
    void onAccept();


private:
	QWidget*     m_pParent;
  QPushButton* m_btnAccept;
  QPushButton* m_btnCancel;
  QCheckBox*   m_cbxGrid;
  QComboBox*   m_cboProjection;
  QLineEdit*   m_txtStarCnt;
  QLineEdit*   m_txtDensity;
  QLineEdit*   m_txtMinSep;
  QLineEdit*   m_txtRadius;
  QLineEdit*   m_txtLatSpace;
  QLineEdit*   m_txtLonSpace;
  QLineEdit*   m_txtProjRadius;
  QLineEdit*   m_txtSemimajor;
  QLineEdit*   m_txtEccentricity;
  QLineEdit*   m_txtinc;
  QLineEdit*   m_txtraan;
  QLineEdit*   m_txtArgPerapsis;
  QLineEdit*   m_txtObliquity;
  QLabel*      m_labels[4];

  bool         m_bShowGrid;
  int          m_nLatStep;
  int          m_nLonStep;
  int          m_nProj;
  int          m_nProjRadius;    // radius of projection screen
  float_t      m_fRadius;        // radius of simulation space, pc
  float_t      m_fDensity;       // stars per pc^3
  float_t      m_fMinSep;        // minimum separation in ly
  uint32_t     m_cntStars;       // number of stars to be calculated
  float_t      m_semimajor;      // semi-major axis in AU
  float_t      m_eccentricity;   //
  float_t      m_inc;            // inclination of orbit, in degrees
  float_t      m_raan;           // right ascension of ascending node, degrees
  float_t      m_argperiapsis;   // argument of periapsis, degree
  float_t      m_obliquity;      // tilt of planet axis, degrees

	void setupUI();                // builds the UI
  void updateValues();           // gets the current values in use...
};
