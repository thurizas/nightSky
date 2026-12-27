
#include "starView.h"
#include "nighsky.h"
#include "logger.h"

#include <QWidget>
#include <QGraphicsScene>
#include <QContextMenuEvent>
#include <QMouseEvent>
#include <QWheelEvent>
#include <QDebug>

#include <QScrollBar>

#include <iostream>


/**********************************************************************************************************************
* function  : 
*
* abstract  : 
*
* parameters: 
*
* retuns    : 
*
* written   : GKHuber Dec 2021
**********************************************************************************************************************/
starView::starView(QWidget* parent) : QGraphicsView(parent), m_pParent(parent)
{ 
	m_pMainWnd = reinterpret_cast<nightSky*>(m_pParent->parentWidget());
	m_defaultCursor = this->cursor();


}


/**********************************************************************************************************************
* function  : 
*
* abstract  :
*
* parameters:
*
* retuns    :
*
* written   : GKHuber Dec 2021
**********************************************************************************************************************/
starView::starView(QGraphicsScene* scene, QWidget* parent) : QGraphicsView(scene, parent), m_pParent(parent)
{  
	m_pMainWnd = reinterpret_cast<nightSky*>(m_pParent->parentWidget());
	m_defaultCursor = this->cursor();
}


/**********************************************************************************************************************
* function  :
*
* abstract  :
*
* parameters:
*
* retuns    :
*
* written   : GKHuber Dec 2021
**********************************************************************************************************************/
starView::~starView()
{

}


/**********************************************************************************************************************
* function  :
*
* abstract  :
*
* parameters:
*
* retuns    :
*
* written   : GKHuber Dec 2021
**********************************************************************************************************************/
void starView::contextMenuEvent(QContextMenuEvent*)
{
	qDebug() << "in context menu handler";
}


/**********************************************************************************************************************
* function  : wheelEvent
*
* abstract  : This handles operations with the mouse wheel.  An unmodified wheel event causes the immage to scroll
*             veritcally (the default behavior).  If the control (CTRL) button is held down, then the image is zoomed
*             either in or out based on the direction of the scroll wheel turning.  Finally, if the alternate key (ALT)
*             is held down we scroll either left or right.
*
* parameters:
*
* retuns    :
*
* written   : GKHuber Dec 2021
**********************************************************************************************************************/
void starView::wheelEvent(QWheelEvent* evt)
{
	float zoomFactor = 1.15;
	int   pixelsperclick = 4;

	float deltaX = evt->angleDelta().x();
	float deltaY = evt->angleDelta().y();

	if (Qt::AltModifier == evt->modifiers())
	{
		if (deltaX > 0) scroll(-pixelsperclick, 0);
		else scroll(pixelsperclick, 0);
	}
	else if (Qt::ControlModifier == evt->modifiers())                      // zooming in/out ...
	{
		if (deltaY > 0) scale(zoomFactor, zoomFactor);
		else scale(1 / zoomFactor, 1 / zoomFactor);
	}
	else
	{
		if (deltaY > 0) scroll(0, pixelsperclick);
		else scroll(0, -pixelsperclick);
	}

	evt->accept();
}


/**********************************************************************************************************************
* function  : mouseMoveEvent
*
* abstract  : By default this gets the current cursor location and shows the location in the status bar.
*             if the left-mouse button is held down, then we drag the map image.
*
* parameters:
*
* retuns    :
*
* written   : GKHuber Dec 2021
*             GKHuber Jan 2026 - modified to support dragging with left mouse button depressed
**********************************************************************************************************************/
void starView::mouseMoveEvent(QMouseEvent* evt)
{
	const int margin = 20;                                  // margin width in pixels

	QPointF   sceneLoc = mapToScene(evt->pos());

	QString strStatus = QString("cursor at %1, %2").arg(sceneLoc.x()).arg(sceneLoc.y());
	m_pMainWnd->statusBar()->showMessage(strStatus);

	if (m_dragging)
	{
		qDebug() << "drag operation in progress.";
		
		double_t dx = (m_ptStart.x() - sceneLoc.x())/100;
		double_t dy = (m_ptStart.x() - sceneLoc.x())/100;

		qDebug() << "     change is: " << dx << ", " << dy << ")";

		horizontalScrollBar()->setValue(dx);
		verticalScrollBar()->setValue(dy);
		update();

		m_ptStart = sceneLoc;

	}

}

/**********************************************************************************************************************
* function  : mousePressEvent
*
* abstract  : 
*
* parameters:
*
* retuns    :
*
* written   : GKHuber Jan 2026
**********************************************************************************************************************/
void starView::mousePressEvent(QMouseEvent* evt)
{
	if (evt->button() == Qt::LeftButton)
	{
		setCursor(Qt::ClosedHandCursor);
		m_dragging = true;
		m_ptStart = mapToScene(evt->pos());            // point where we are at
	}
	else if (evt->button() == Qt::MiddleButton)
	{
		m_ptStart = mapToScene(evt->pos());
		centerOn(m_ptStart.x(), m_ptStart.y());
		update();
	}
	else if (evt->button() == Qt::RightButton)
	{
		qDebug() << "right mouse pressed";
	}
	else
	{
		CLogger::getInstance()->outMsg(cmdLine, CLogger::level::ERR, "unknown mouse button");
	}

	QGraphicsView::mousePressEvent(evt);
}

/**********************************************************************************************************************
* function  : mouseReleaseEvent
*
* abstract  : 
*
* parameters:
*
* retuns    :
*
* written   :  GKHuber Jan 2026
**********************************************************************************************************************/
void starView::mouseReleaseEvent(QMouseEvent* evt)
{
	if (evt->button() == Qt::LeftButton)
	{
		setCursor(m_defaultCursor);
		m_dragging = false;
	}
	else if (evt->button() == Qt::MiddleButton)
	{
		qDebug() << "middle mouse released";
	}
	else if(evt->button() == Qt::RightButton)
	{
		qDebug() << "right mouse released";
	}
	else
	{
		CLogger::getInstance()->outMsg(cmdLine, CLogger::level::ERR, "unknown mouse button");
	}

	QGraphicsView::mouseReleaseEvent(evt);
}
