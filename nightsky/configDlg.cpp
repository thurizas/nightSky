#include <QString>
#include <QHBoxLayout>
#include <QLabel>
#include <QDebug>

#include "configDlg.h"
#include "nighsky.h"


/**********************************************************************************************************************************************************************************
 * function  : closeEvent
 *
 * abstract  :
 *
 * parameters:
 *
 * returns   : void
 *
 * written   : GKHuber Nov 2021
 ************************************************************************************************************************************************************************************/
configDlg::configDlg(QWidget* p): QDialog(p), m_pParent(p)
{
    setupUI();
    updateValues();
}



/**********************************************************************************************************************************************************************************
 * function  : closeEvent
 *
 * abstract  :
 *
 * parameters:
 *
 * returns   : void
 *
 * written   : GKHuber Nov 2021
 ************************************************************************************************************************************************************************************/
configDlg::~configDlg()
{

}



/*********************************************************************************************************************
 * function  : setupUI
 *
 * abstract  :
 *
 * parameters:
 *
 * returns   : void
 *
 * written   : GKHuber Nov 2021
 * modified  : reformulated to use QGridLayout and add a section for planetary orbital parameters
 *********************************************************************************************************************/
void configDlg::setupUI()
{
    //QWidget*     layoutWidget;
    QGridLayout* gridLayout;
    QHBoxLayout* hboxLayout;
    QSpacerItem* spacerItem;

    // set up for for use with the dialog...
    QFont font;
    font.setFamily(QString::fromUtf8("Courier New"));
    font.setPointSize(12);

    if (this->objectName().isEmpty())
        this->setObjectName(QString::fromUtf8("configDialog"));
    this->setWindowTitle("Configuration Parameters");
    this->resize(434, 392);

    gridLayout = new QGridLayout(this);
    gridLayout->setObjectName(QString("gridLayout"));

    // controls for dealing with displaying grid ....
    m_cbxGrid = new QCheckBox();
    m_cbxGrid->setText("Display Grid");
    m_cbxGrid->setObjectName(QString("m_cbxGrid"));
    m_cbxGrid->setFont(font);

    // ... set up labels for use with lat/long entry fields ...
    for (int ndx = 0; ndx < 4; ndx++)
    {
        m_labels[ndx] = new QLabel();
        m_labels[ndx]->setObjectName(QString("label%1").arg(ndx + 2));
        m_labels[ndx]->setEnabled(false);
        m_labels[ndx]->setFont(font);
    }
    m_labels[0]->setText("Latitude spacing");
    m_labels[1]->setText("Longitude spacing");
    m_labels[2]->setText("Degrees");
    m_labels[3]->setText("Degrees");

    m_txtLatSpace = new QLineEdit();
    m_txtLatSpace->setObjectName(QString::fromUtf8("m_edtLatSpace"));
    m_txtLatSpace->setEnabled(false);
    m_txtLatSpace->setFont(font);
        
    m_txtLonSpace = new QLineEdit();
    m_txtLonSpace->setObjectName(QString::fromUtf8("m_ednLonSpace"));
    m_txtLonSpace->setEnabled(false);
    m_txtLonSpace->setFont(font);

    // set up controls for getting projection to use....
    QLabel* label6 = new QLabel();
    label6->setObjectName(QString::fromUtf8("label6"));
    label6->setFont(font);
    label6->setText("Projection Type:");
    
    m_cboProjection = new QComboBox();
    m_cboProjection->setObjectName(QString::fromUtf8("m_cboProjection"));
    m_cboProjection->setFont(font);
    m_cboProjection->insertItem(0, "choose a projection");
    m_cboProjection->insertItem(1, "Mollweide");
    m_cboProjection->insertItem(2, "Orthrographic");

    // second divider...now working with simulation properties.....
    QFrame* line2 = new QFrame(this);
    line2->setObjectName(QString("line_2"));
    line2->setFrameShape(QFrame::HLine);
    line2->setFrameShadow(QFrame::Sunken);

    QLabel* label = new QLabel(this);
    label->setObjectName(QString("label"));
    label->setFont(font);
    label->setText("Simulation Properties");

    QLabel* label10 = new QLabel();
    label10->setObjectName(QString("label_2"));
    label10->setText("Radius of Projection:");
    label10->setFont(font);
    
    m_txtProjRadius = new QLineEdit();
    m_txtProjRadius->setObjectName(QString("m_nProjRadius"));

    QLabel* label11 = new QLabel();
    label11->setObjectName(QString("label11"));
    label11->setText("AU");
    label11->setFont(font);
    
    QLabel* label8 = new QLabel();
    label8->setObjectName(QString("label8"));
    label8->setText("Stellar Density:");
    label8->setFont(font);
    
    m_txtDensity = new QLineEdit();
    m_txtDensity->setObjectName(QString("m_txtDensity"));
    m_txtDensity->setFont(font);
    
    QLabel* label12 = new QLabel();
    label12->setObjectName(QString("label12"));
    label12->setText("stars/pc^3");
    label12->setFont(font);

    QLabel* label27 = new  QLabel();
    label27->setObjectName(QString("label27"));
    label27->setText("Minimum interstellar separation:");
    label27->setFont(font);

    m_txtMinSep = new QLineEdit();
    m_txtMinSep->setObjectName(QString("m_txtMinSep"));
    m_txtMinSep->setFont(font);

    QLabel* label28 = new QLabel();
    label28->setObjectName(QString("label28"));
    label28->setText("ly");
    label28->setFont(font);

    QLabel* label9 = new QLabel();
    label9->setObjectName(QString("label9"));
    label9->setText("Radius of Space:");
    label9->setFont(font);
       
    m_txtRadius = new QLineEdit();
    m_txtRadius->setObjectName(QString("m_txtRadius"));
    m_txtRadius->setFont(font);   

    QLabel* label13 = new QLabel();
    label13->setObjectName(QString("label13"));
    label13->setFont(font);
    label13->setText("parsecs");
    
    QLabel* label7 = new QLabel();
    label7->setObjectName(QString("label7"));
    label7->setText("Number of Stars:");
    label7->setFont(font);
    
    m_txtStarCnt = new QLineEdit();
    m_txtStarCnt->setObjectName(QString("m_txtStarCnt"));
    m_txtStarCnt->setFont(font);
    m_txtStarCnt->setReadOnly(true);
    m_txtStarCnt->setEnabled(false);

    QLabel* label14 = new QLabel();
    label14->setObjectName("label14");
    label14->setFont(font);
    label14->setText("stars");

    // third divider...planetary orbit controls....
    QLabel* label1 = new QLabel(this);
    label1->setObjectName(QString::fromUtf8("label1"));
    label1->setFont(font);
    label1->setText("Planetary Orbit");

    QFrame* line1 = new QFrame(this);
    line1->setObjectName(QString("line1"));
    line1->setFrameShape(QFrame::HLine);
    line1->setFrameShadow(QFrame::Sunken);

    QLabel* label15 = new QLabel();                                            // semi-major axis
    label15->setFont(font);
    label15->setText("semi-major axis:");
    
    m_txtSemimajor = new QLineEdit();
    m_txtSemimajor->setObjectName("semimajor");
    m_txtSemimajor->setFont(font);

    QLabel* label20 = new QLabel();
    label20->setObjectName(QString("label20"));
    label20->setFont(font);
    label20->setText("AU");

    QLabel* label16 = new QLabel();                                            // eccentricity
    label16->setObjectName(QString("label16"));
    label16->setFont(font);
    label16->setText("eccentricity");

    m_txtEccentricity = new QLineEdit();
    m_txtEccentricity->setObjectName("semimajor");
    m_txtEccentricity->setFont(font);

    QLabel* label21 = new QLabel();
    label20->setObjectName(QString("label21"));
    label20->setFont(font);
    label20->setText("");

    QLabel* label25 = new QLabel();                                            // inclination of orbit
    label25->setObjectName(QString("label15"));
    label25->setFont(font);
    label25->setText("orbit inclination");

    m_txtinc = new QLineEdit();
    m_txtinc->setObjectName("semimajor");
    m_txtinc->setFont(font);

    QLabel* label26 = new QLabel();
    label26->setObjectName(QString("label26"));
    label26->setFont(font);
    label26->setText("degrees");

    QLabel* label17 = new QLabel();                                            // longitude of ascending node
    label17->setObjectName(QString("label17"));
    label17->setFont(font);
    label17->setText("lon ascending node");

    m_txtraan = new QLineEdit();
    m_txtraan->setObjectName("semimajor");
    m_txtraan->setFont(font);

    QLabel* label22 = new QLabel();
    label22->setObjectName(QString("label22"));
    label22->setFont(font);
    label22->setText("degrees");

    QLabel* label18 = new QLabel();                                            // argument of periapsis
    label18->setObjectName(QString("label18"));
    label18->setFont(font);
    label18->setText("arg of periapsis");

    m_txtArgPerapsis = new QLineEdit();
    m_txtArgPerapsis->setObjectName("semimajor");
    m_txtArgPerapsis->setFont(font);

    QLabel* label23 = new QLabel();
    label23->setObjectName(QString("label23"));
    label23->setFont(font);
    label23->setText("degrees");

    QLabel* label19 = new QLabel();                                            // obliquity
    label19->setObjectName(QString("label19"));
    label19->setFont(font);
    label19->setText("obliquity");

    m_txtObliquity = new QLineEdit();
    m_txtObliquity->setObjectName("obliquity");
    m_txtObliquity->setFont(font);

    
    QLabel* label24 = new QLabel();
    label24->setObjectName(QString("label24"));
    label24->setFont(font);
    label24->setText("degrees");

    // set up button box....
    hboxLayout = new QHBoxLayout(this);
    hboxLayout->setSpacing(6);
    hboxLayout->setObjectName(QString::fromUtf8("hboxLayout"));
    hboxLayout->setContentsMargins(0, 0, 0, 0);

    spacerItem = new QSpacerItem(131, 31, QSizePolicy::Expanding, QSizePolicy::Minimum);

    m_btnAccept = new QPushButton();
    m_btnAccept->setObjectName(QString::fromUtf8("m_btnAccept"));
    m_btnAccept->setText("Accept");

    m_btnCancel = new QPushButton();
    m_btnCancel->setObjectName(QString::fromUtf8("m_btnCancel"));
    m_btnCancel->setText("Cancel");

    hboxLayout->addItem(spacerItem);
    hboxLayout->addWidget(m_btnAccept);
    hboxLayout->addWidget(m_btnCancel);

    // set up first section - display information
    gridLayout->addWidget(m_cbxGrid, 0, 0, 1, 3);
    gridLayout->addWidget(m_labels[0], 1, 0);
    gridLayout->addWidget(m_txtLatSpace, 1, 1);
    gridLayout->addWidget(m_labels[2], 1, 2);

    gridLayout->addWidget(m_labels[1], 2, 0);
    gridLayout->addWidget(m_txtLonSpace, 2, 1);
    gridLayout->addWidget(m_labels[3], 2, 2);

    gridLayout->addWidget(label6, 3, 0);
    gridLayout->addWidget(m_cboProjection, 3, 1, 1, 2);

    // set up second section - simulation parameters
    gridLayout->addWidget(label, 4, 0);         
    gridLayout->addWidget(line2, 4, 1, 1, 2);

    gridLayout->addWidget(label10, 5, 0);
    gridLayout->addWidget(m_txtProjRadius, 5, 1);
    gridLayout->addWidget(label11, 5, 2);

    gridLayout->addWidget(label8, 6, 0);
    gridLayout->addWidget(m_txtDensity, 6, 1);
    gridLayout->addWidget(label12, 6, 2);

    gridLayout->addWidget(label27, 7, 0);
    gridLayout->addWidget(m_txtMinSep, 7, 1);
    gridLayout->addWidget(label28, 7, 2);

    gridLayout->addWidget(label9, 8, 0);
    gridLayout->addWidget(m_txtRadius, 8, 1);
    gridLayout->addWidget(label13, 8, 2);

    gridLayout->addWidget(label7, 9, 0);
    gridLayout->addWidget(m_txtStarCnt, 9, 1);
    gridLayout->addWidget(label14, 9, 2);

    // set up third section -- planetary orbit parameters
    gridLayout->addWidget(label1, 10, 0);
    gridLayout->addWidget(line1, 10, 1,1,2);

    gridLayout->addWidget(label15, 11, 0);
    gridLayout->addWidget(m_txtSemimajor, 11, 1);
    gridLayout->addWidget(label20, 11, 2);

    gridLayout->addWidget(label16, 12, 0);
    gridLayout->addWidget(m_txtEccentricity, 12, 1);
    gridLayout->addWidget(label21, 12, 2);

    gridLayout->addWidget(label25, 13, 0);
    gridLayout->addWidget(m_txtinc, 13, 1);
    gridLayout->addWidget(label26, 13, 2);

    gridLayout->addWidget(label17, 14, 0);
    gridLayout->addWidget(m_txtraan, 14, 1);
    gridLayout->addWidget(label22, 14, 2);

    gridLayout->addWidget(label18, 15, 0);
    gridLayout->addWidget(m_txtArgPerapsis, 15, 1);
    gridLayout->addWidget(label23, 15, 2);

    gridLayout->addWidget(label19, 16, 0);
    gridLayout->addWidget(m_txtObliquity, 16, 1);
    gridLayout->addWidget(label24, 16, 2);

    gridLayout->addLayout(hboxLayout, 17, 0, 1, 3);

    // set up signals/slots....
    QObject::connect(m_btnAccept, SIGNAL(clicked()), this, SLOT(onAccept()));
    QObject::connect(m_btnCancel, SIGNAL(clicked()), this, SLOT(reject()));
    QObject::connect(m_cbxGrid, SIGNAL(stateChanged(int)), this, SLOT(onGridChecked()));
    QObject::connect(m_txtDensity, SIGNAL(textChanged(const QString&)), this, SLOT(calcNbrStar()));
    QObject::connect(m_txtRadius, SIGNAL(textChanged(const QString&)), this, SLOT(calcNbrStar()));
}



/**********************************************************************************************************************************************************************************
 * function  :  
 *
 * abstract  :
 *
 * parameters:
 *
 * returns   : void
 *
 * written   : GKHuber Nov 2021
 ************************************************************************************************************************************************************************************/
void configDlg::updateValues()
{
    bool bCheck = reinterpret_cast<nightSky*>(m_pParent)->getDisplayGrid();
    Qt::CheckState checked = (bCheck ? Qt::Checked : Qt::Unchecked);    // convert true/false into Qt::CheckState value.
    m_cbxGrid->setCheckState(checked);
    m_txtLatSpace->setText(QString("%1").arg(reinterpret_cast<nightSky*>(m_pParent)->getLatSpacing()));
    m_txtLonSpace->setText(QString("%1").arg(reinterpret_cast<nightSky*>(m_pParent)->getLonSpacing()));
    m_cboProjection->setCurrentIndex(reinterpret_cast<nightSky*>(m_pParent)->getProjType());
    
    m_txtProjRadius->setText(QString("%1").arg(reinterpret_cast<nightSky*>(m_pParent)->getProjRadius()));
    m_txtDensity->setText(QString("%1").arg(reinterpret_cast<nightSky*>(m_pParent)->getStellarDensity()));
    m_txtRadius->setText(QString("%1").arg(reinterpret_cast<nightSky*>(m_pParent)->getSimRadius()));
    m_txtMinSep->setText(QString("%1").arg(reinterpret_cast<nightSky*>(m_pParent)->getMinSep()));
    m_txtStarCnt->setText(QString("%1").arg(m_cntStars));

    m_txtSemimajor->setText(QString("%1").arg(reinterpret_cast<nightSky*>(m_pParent)->getSemimajor()));
    m_txtEccentricity->setText(QString("%1").arg(reinterpret_cast<nightSky*>(m_pParent)->getEccn()));
    m_txtinc->setText(QString("%1").arg(reinterpret_cast<nightSky*>(m_pParent)->getInc()));
    m_txtraan->setText(QString("%1").arg(reinterpret_cast<nightSky*>(m_pParent)->getRaan()));
    m_txtArgPerapsis->setText(QString("%1").arg(reinterpret_cast<nightSky*>(m_pParent)->getPerapsis()));
    m_txtObliquity->setText(QString("%1").arg(reinterpret_cast<nightSky*>(m_pParent)->getObliquity()));
}



/**********************************************************************************************************************************************************************************
 * function  :  
 *
 * abstract  :
 *
 * parameters:
 *
 * returns   : void
 *
 * written   : GKHuber Nov 2021
 ************************************************************************************************************************************************************************************/
void configDlg::onGridChecked()
{
    bool checked = m_cbxGrid->isChecked();

    for (int ndx = 0; ndx < 4; ndx++)
    {
        m_labels[ndx]->setEnabled(checked);
    }
    m_txtLatSpace->setEnabled(checked);
    m_txtLonSpace->setEnabled(checked);
}



/**********************************************************************************************************************************************************************************
 * function  :  
 *
 * abstract  :
 *
 * parameters:
 *
 * returns   : void
 *
 * written   : GKHuber Nov 2021
 ************************************************************************************************************************************************************************************/
void configDlg::calcNbrStar()
{
    float radius = reinterpret_cast<nightSky*>(m_pParent)->getSimRadius();
    float density = reinterpret_cast<nightSky*>(m_pParent)->getStellarDensity();

    m_cntStars = 4 * PI * radius * radius * radius * density / 3;
}



/**********************************************************************************************************************
 * function  :  
 *
 * abstract  : gets the values from the controls and store in member variables.
 *
 * parameters:
 *
 * returns   : void
 *
 * written   : GKHuber Nov 2021
 *********************************************************************************************************************/
void configDlg::onAccept()
{
    m_bShowGrid = m_cbxGrid->isChecked();
    m_nLatStep = m_txtLatSpace->text().toInt();
    m_nLonStep = m_txtLonSpace->text().toInt();
    m_nProj = m_cboProjection->currentIndex();
    m_nProjRadius = m_txtProjRadius->text().toInt();
    m_fRadius = m_txtRadius->text().toFloat();
    m_fDensity = m_txtDensity->text().toFloat();
    m_fMinSep = m_txtMinSep->text().toFloat();
    m_cntStars = m_txtStarCnt->text().toInt();
    m_semimajor = m_txtSemimajor->text().toFloat();
    m_eccentricity = m_txtEccentricity->text().toFloat();
    m_raan = m_txtraan->text().toFloat();
    m_inc = m_txtinc->text().toFloat();
    m_argperiapsis = m_txtArgPerapsis->text().toFloat();
    m_obliquity = m_txtObliquity->text().toFloat();

    QDialog::accept();
}