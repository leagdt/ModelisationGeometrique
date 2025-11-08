#ifndef __Qte__
#define __Qte__

#include <QtWidgets/qmainwindow.h>
#include <QTime>

#include "realtime.h"
#include "meshcolor.h"
#include "blobs.h"

QT_BEGIN_NAMESPACE
	namespace Ui { class Assets; }
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
  Q_OBJECT
private:
  Ui::Assets* uiw;           //!< Interface

  MeshWidget* meshWidget;   //!< Viewer
  MeshColor meshColor;		//!< Mesh.
  Blobs*     blobs;

public:
  MainWindow();
  ~MainWindow();
  void CreateActions();
  void UpdateGeometry();

public slots:
  void editingSceneLeft(const Ray&);
  void editingSceneRight(const Ray&);
  void BoxMeshExample();
  void SphereImplicitExample();
  void BlobExample();
  void BlobExampleCurve();
  void MultiBlobExample();
  void MultiBlobSegExample();
  void VieillissementExample();
  void ResetCamera();
  void UpdateMaterial();
  void initBlobs();
  void UpdateBlobs();
};

#endif
