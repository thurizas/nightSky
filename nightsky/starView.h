#pragma once

/************************************************************************************************************
 * class   : starView
 *
 * Abstract: This class implements a custom QGraphicsView for displaying the star map as a two-dimensional 
 *           representation
 *
 * inherits: QGraphicsView
 *
 * Funcions:
 *
 * Written : Dec 2021 (gkhuber)
 ***********************************************************************************************************/

#include <QGraphicsView>
#include <QCursor>

class QWidget;
class QGraphicsScene;
class QContextMenuEvent;
class QMouseEvent;
class QWheelEvent;
class nightSky;

class starView : public QGraphicsView
{
	Q_OBJECT

public:
	starView(QWidget* parent = nullptr);
	starView(QGraphicsScene* scene, QWidget* parent = nullptr);
	~starView();

protected:
	void contextMenuEvent(QContextMenuEvent*);
	void mouseMoveEvent(QMouseEvent*);
	void mousePressEvent(QMouseEvent*);
	void mouseReleaseEvent(QMouseEvent*);
	void wheelEvent(QWheelEvent*);

private:
	QWidget*       m_pParent;
	nightSky*      m_pMainWnd;

	bool           m_dragging = false;
	QCursor        m_defaultCursor;
	QPointF        m_ptStart;
};
