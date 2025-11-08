#include "qte.h"
#include "implicits.h"
#include "ui_interface.h"
#include "blobs.h"
#include "mathematics.h"
#include <chrono>

MainWindow::MainWindow() : QMainWindow(), uiw(new Ui::Assets)
{
    blobs = nullptr;

	// Chargement de l'interface
    uiw->setupUi(this);

	// Chargement du GLWidget
	meshWidget = new MeshWidget;
	QGridLayout* GLlayout = new QGridLayout;
	GLlayout->addWidget(meshWidget, 0, 0);
	GLlayout->setContentsMargins(0, 0, 0, 0);
    uiw->widget_GL->setLayout(GLlayout);

	// Creation des connect
	CreateActions();

	meshWidget->SetCamera(Camera(Vector(10, 0, 0), Vector(0.0, 0.0, 0.0)));
}

MainWindow::~MainWindow()
{
	delete meshWidget;
}

void MainWindow::CreateActions()
{
	// Buttons
    connect(uiw->boxMesh, SIGNAL(clicked()), this, SLOT(BoxMeshExample()));
    connect(uiw->sphereImplicit, SIGNAL(clicked()), this, SLOT(SphereImplicitExample()));
    connect(uiw->blob, SIGNAL(clicked()), this, SLOT(BlobExample()));
    connect(uiw->blobCurve, SIGNAL(clicked()), this, SLOT(BlobExampleCurve()));
    connect(uiw->multiBlob, SIGNAL(clicked()), this, SLOT(MultiBlobExample()));
    connect(uiw->multiBlob_2, SIGNAL(clicked()), this, SLOT(MultiBlobSegExample()));
    connect(uiw->vieillissement, SIGNAL(clicked()), this, SLOT(VieillissementExample()));
    connect(uiw->AnimatedBlob, SIGNAL(clicked()), this, SLOT(initBlobs()));
    connect(uiw->resetcameraButton, SIGNAL(clicked()), this, SLOT(ResetCamera()));
    connect(uiw->wireframe, SIGNAL(clicked()), this, SLOT(UpdateMaterial()));
    connect(uiw->radioShadingButton_1, SIGNAL(clicked()), this, SLOT(UpdateMaterial()));
    connect(uiw->radioShadingButton_2, SIGNAL(clicked()), this, SLOT(UpdateMaterial()));
    connect(uiw->nbPointBlob, SIGNAL(valueChanged(int)), this, SLOT(initBlobs()));
    connect(uiw->nbSegmentBlob, SIGNAL(valueChanged(int)), this, SLOT(initBlobs()));


	// Widget edition
	connect(meshWidget, SIGNAL(_signalEditSceneLeft(const Ray&)), this, SLOT(editingSceneLeft(const Ray&)));
    connect(meshWidget, SIGNAL(_signalEditSceneRight(const Ray&)), this, SLOT(editingSceneRight(const Ray&)));
    connect(meshWidget, SIGNAL(_signalUpdate()), this, SLOT(UpdateBlobs()));

}

void MainWindow::editingSceneLeft(const Ray&)
{
}

void MainWindow::editingSceneRight(const Ray&)
{
}

void MainWindow::BoxMeshExample()
{
    Box box = Box(4.0);
    Mesh boxMesh = Mesh();
    boxMesh = boxMesh.MeshBoxWireThick(box, 0.2);


    Blobs* blob = new Blobs();
    for(int i = 0; i<5; i++){
        Vector point = box.randomInsideVector();
        Vector dir = random_direction();
        blob->addBlob(new Point(point), 0.5);
        blob->addBlob(new Segment(point, point+dir), 0.25);
        Vector p1, p2;
        if(box.IntersectRay(point, dir, p1, p2)){
            blob->addBlob(new Segment(p1, p2), 0.1);
        }

    }


    // Mesh boxMesh = Mesh(Box(1.0));

    // std::vector<Color> cols;
    // cols.resize(boxMesh.Vertexes());
 //    for (size_t i = 0; i < cols.size(); i++)
 //        cols[i] = Color(double(i) / 6.0, fmod(double(i) * 39.478378, 1.0), 1.0);

    // meshColor = MeshColor(boxMesh, cols, boxMesh.VertexIndexes());
    // UpdateGeometry();

    Mesh implicitMesh;
    blob->Polygonize(120, implicitMesh, box);

    double nbVertexImplicitMesh = implicitMesh.Vertexes();

    implicitMesh.Merge(boxMesh);

    std::vector<Color> combinedColors;
    combinedColors.resize(implicitMesh.Vertexes());

    // Couleurs pour le blob
    for (size_t i = 0; i < nbVertexImplicitMesh; ++i)
        combinedColors[i] = Color(0.8, 0.8, 0.8);

    // Couleurs pour la boîte (semi-transparente)
    for (size_t i = nbVertexImplicitMesh; i < implicitMesh.Vertexes(); ++i)
        combinedColors[i] = Color(1.0, 0.0, 0.0);

    meshColor = MeshColor(implicitMesh, combinedColors, implicitMesh.VertexIndexes());
    UpdateGeometry();
}

void MainWindow::SphereImplicitExample()
{
    printf("je fais une sphère ");
  AnalyticScalarField implicit;

  Mesh implicitMesh;
  implicit.Polygonize(31, implicitMesh, Box(2.0));

  std::vector<Color> cols;
  cols.resize(implicitMesh.Vertexes());
  for (size_t i = 0; i < cols.size(); i++)
    cols[i] = Color(0.8, 0.8, 0.8);

  meshColor = MeshColor(implicitMesh, cols, implicitMesh.VertexIndexes());
  UpdateGeometry();
}

void MainWindow::BlobExample(){
    printf("je fais un blob");

    auto debut = std::chrono::high_resolution_clock::now();
    Blobs* blob = new Blobs();
    //blob->addBlob(new Point(), 1.5);
    //blob->addBlob(new Point(Vector(0,0,2)), 1.5);
    //blob->addBlob(new Segment(Vector(0,0,1), Vector(3, 0, 1)), 1.0);
    Courbe* c = new Courbe(0.0, 0.5, -1.5, 0.5, 0, 4.0);// 137.2x^{3}-205.20x^{2}+98.30x-15.00
    //Courbe* c = new Courbe(5.08, 0.06, -1.3, 0, -0.8, 0.8);
    //Courbe* c = new Courbe(1.08, 0.06, -1.3, 0, -1.6, 1.6);
    //Courbe* c = new Courbe(0.08, 0.06, -1.3, 0, -5, 5);
    blob->addBlob(c, 0.5);

    Mesh implicitMesh;
    blob->Polygonize(200, implicitMesh, Box(Vector(-5), Vector(5)));

    std::vector<Color> cols;
    cols.resize(implicitMesh.Vertexes());
    for (size_t i = 0; i < cols.size(); i++)
        cols[i] = Color(0.8, 0.8, 0.8);

    meshColor = MeshColor(implicitMesh, cols, implicitMesh.VertexIndexes());
    auto fin = std::chrono::high_resolution_clock::now();

    auto duree = std::chrono::duration_cast<std::chrono::microseconds>(fin - debut);
    std::cout << "Temps d'execution : " << duree.count() << " microsecondes\n";

    std::chrono::duration<double> duree_sec = duree;
    auto duree_ms = std::chrono::duration_cast<std::chrono::milliseconds>(duree);

    std::cout << "Temps d'execution : " << duree_ms.count() << " millisecondes\n";
    std::cout << "Temps d'execution : " << duree_sec.count() << " secondes\n";
    UpdateGeometry();
}

void MainWindow::BlobExampleCurve(){
    auto debut = std::chrono::high_resolution_clock::now();

    printf("je fais un blob");
    Blobs* blob1 = new Blobs();
    Blobs* blob2 = new Blobs();
    Blobs* blob3 = new Blobs();
    Blobs* blob4 = new Blobs();
    Blobs* blob5 = new Blobs();
    Blobs* blob6 = new Blobs();
    Blobs* blob7 = new Blobs();
    Blobs* blob8 = new Blobs();
    Blobs* blob9 = new Blobs();
    Blobs* blob10 = new Blobs();
    Blobs* blob11 = new Blobs();
    Blobs* blob12 = new Blobs();


    UnionNode* blobRessort = new UnionNode();
    Blobs* blob = new Blobs();


    // =======================  Helix 3 tours (omega=2π, v=1.5)  =======================

    // Segment 1 : t ∈ [0,1] local
    Quadrique* qx1 = new Quadrique(-0.828427124746, -0.171572875254, 1);
    Quadrique* qy1 = new Quadrique(-0.828427124746, 1.82842712475, 0);
    // Quadrique* qx1 = new Quadrique(5, -4, 1);
    // Quadrique* qy1 = new Quadrique(-0.0, 1.0, 0);
    Quadrique* qz1 = new Quadrique(0, 0.375, 0);
    QuadriqueCurve* seg1 = new QuadriqueCurve(qx1, qy1, qz1);

    // Segment 2 : t ∈ [0,1] local
    Quadrique* qx2 = new Quadrique(0.828427124746, -1.82842712475, 6.12323399574e-17);
    Quadrique* qy2 = new Quadrique(-0.828427124746, -0.171572875254, 1);
    Quadrique* qz2 = new Quadrique(0, 0.375, 0.375);
    QuadriqueCurve* seg2 = new QuadriqueCurve(qx2, qy2, qz2);

    // Segment 3 : t ∈ [0,1] local
    Quadrique* qx3 = new Quadrique(0.828427124746, 0.171572875254, -1);
    Quadrique* qy3 = new Quadrique(0.828427124746, -1.82842712475, 1.22464679915e-16);
    Quadrique* qz3 = new Quadrique(0, 0.375, 0.75);
    QuadriqueCurve* seg3 = new QuadriqueCurve(qx3, qy3, qz3);

    // Segment 4 : t ∈ [0,1] local
    Quadrique* qx4 = new Quadrique(-0.828427124746, 1.82842712475, -1.83697019872e-16);
    Quadrique* qy4 = new Quadrique(0.828427124746, 0.171572875254, -1);
    Quadrique* qz4 = new Quadrique(0, 0.375, 1.125);
    QuadriqueCurve* seg4 = new QuadriqueCurve(qx4, qy4, qz4);

    // Segment 5 : t ∈ [0,1] local
    Quadrique* qx5 = new Quadrique(-0.828427124746, -0.171572875254, 1);
    Quadrique* qy5 = new Quadrique(-0.828427124746, 1.82842712475, -2.44929359829e-16);
    Quadrique* qz5 = new Quadrique(0, 0.375, 1.5);
    QuadriqueCurve* seg5 = new QuadriqueCurve(qx5, qy5, qz5);

    // Segment 6 : t ∈ [0,1] local
    Quadrique* qx6 = new Quadrique(0.828427124746, -1.82842712475, 3.06161699787e-16);
    Quadrique* qy6 = new Quadrique(-0.828427124746, -0.171572875254, 1);
    Quadrique* qz6 = new Quadrique(0, 0.375, 1.875);
    QuadriqueCurve* seg6 = new QuadriqueCurve(qx6, qy6, qz6);

    // Segment 7 : t ∈ [0,1] local
    Quadrique* qx7 = new Quadrique(0.828427124746, 0.171572875254, -1);
    Quadrique* qy7 = new Quadrique(0.828427124746, -1.82842712475, 3.67394039744e-16);
    Quadrique* qz7 = new Quadrique(0, 0.375, 2.25);
    QuadriqueCurve* seg7 = new QuadriqueCurve(qx7, qy7, qz7);

    // Segment 8 : t ∈ [0,1] local
    Quadrique* qx8 = new Quadrique(-0.828427124746, 1.82842712475, -4.89858719659e-16);
    Quadrique* qy8 = new Quadrique(0.828427124746, 0.171572875254, -1);
    Quadrique* qz8 = new Quadrique(0, 0.375, 2.625);
    QuadriqueCurve* seg8 = new QuadriqueCurve(qx8, qy8, qz8);

    // Segment 9 : t ∈ [0,1] local
    Quadrique* qx9 = new Quadrique(-0.828427124746, -0.171572875254, 1);
    Quadrique* qy9 = new Quadrique(-0.828427124746, 1.82842712475, -6.12323399574e-16);
    Quadrique* qz9 = new Quadrique(0, 0.375, 3.0);
    QuadriqueCurve* seg9 = new QuadriqueCurve(qx9, qy9, qz9);

    // Segment 10 : t ∈ [0,1] local
    Quadrique* qx10 = new Quadrique(0.828427124746, -1.82842712475, 6.12323399574e-16);
    Quadrique* qy10 = new Quadrique(-0.828427124746, -0.171572875254, 1);
    Quadrique* qz10 = new Quadrique(0, 0.375, 3.375);
    QuadriqueCurve* seg10 = new QuadriqueCurve(qx10, qy10, qz10);

    // Segment 11 : t ∈ [0,1] local
    Quadrique* qx11 = new Quadrique(0.828427124746, 0.171572875254, -1);
    Quadrique* qy11 = new Quadrique(0.828427124746, -1.82842712475, 7.34788079488e-16);
    Quadrique* qz11 = new Quadrique(0, 0.375, 3.75);
    QuadriqueCurve* seg11 = new QuadriqueCurve(qx11, qy11, qz11);

    // Segment 12 : t ∈ [0,1] local
    Quadrique* qx12 = new Quadrique(-0.828427124746, 1.82842712475, -8.57252759403e-16);
    Quadrique* qy12 = new Quadrique(0.828427124746, 0.171572875254, -1);
    Quadrique* qz12 = new Quadrique(0, 0.375, 4.125);
    QuadriqueCurve* seg12 = new QuadriqueCurve(qx12, qy12, qz12);

    // =======================  Fin des 12 segments  =======================


    blob1->addBlob(seg1, 0.5);
    blob2->addBlob(seg2, 0.5);
    blob3->addBlob(seg3, 0.5);
    blob4->addBlob(seg4, 0.5);
    blob5->addBlob(seg5, 0.5);
    blob6->addBlob(seg6, 0.5);
    blob7->addBlob(seg7, 0.5);
    blob8->addBlob(seg8, 0.5);
    blob9->addBlob(seg9, 0.5);
    blob10->addBlob(seg10, 0.5);
    blob11->addBlob(seg11, 0.5);
    blob12->addBlob(seg12, 0.5);


    blob->addBlob(seg1, 0.5);
    blob->addBlob(seg2, 0.5);
    blob->addBlob(seg3, 0.5);
    blob->addBlob(seg4, 0.5);
    blob->addBlob(seg5, 0.5);
    blob->addBlob(seg6, 0.5);
    blob->addBlob(seg7, 0.5);
    blob->addBlob(seg8, 0.5);
    blob->addBlob(seg9, 0.5);
    blob->addBlob(seg10, 0.5);
    blob->addBlob(seg11, 0.5);
    blob->addBlob(seg12, 0.5);


    blobRessort = new UnionNode(blob1,
                    new UnionNode(blob2,
                        new UnionNode(blob3,
                            new UnionNode(blob4,
                                new UnionNode(blob5,
                                    new UnionNode(blob6,
                                        new UnionNode(blob7,
                                            new UnionNode(blob8,
                                                new UnionNode(blob9,
                                                    new UnionNode(blob10,
                                                        new UnionNode(blob11, blob12)))))))))));

    Blobs* blobFix = new Blobs();

    // 3 points fixes
    // blobFix->addBlob(new Point(Vector(0.5, 0.0, 2.0)), -0.6);
    // blobFix->addBlob(new Point(Vector(0.5, 0.0, 2.5)), 1.5);
    // blobFix->addBlob(new Point(Vector(0.0, 1.0, 1.5)), 1.3);
    // blobFix->addBlob(new Point(Vector(0.0, 1.5, 1.5)), -0.4);

    blobFix->addBlob(new Point(Vector(0.0, 0.4, 1.0)), 2.3);
    blobFix->addBlob(new Point(Vector(0.0, 0.4, 3.5)), 2.5);

    // =======================
    // BLOBS FIXES : SEGMENTS
    // =======================
    // 2 segments fixes
    blobFix->addBlob(new Segment(Vector(1.0, 1.0, 0.5), Vector(0.0, 1.0, 1.5)), 0.5);
    blobFix->addBlob(new Segment(Vector(0.5, 0.0, 2.5), Vector(-1.5, -0.5, 1.5)), 0.7);

    blob->addBlob(new Point(Vector(0.0, 0.4, 1.0)), 1.3);
    blob->addBlob(new Point(Vector(0.0, 0.4, 3.5)), 1.5);

    // =======================
    // BLOBS FIXES : SEGMENTS
    // =======================
    // 2 segments fixes
    blob->addBlob(new Segment(Vector(1.0, 1.0, 0.5), Vector(0.0, 1.0, 1.5)), 0.5);
    blob->addBlob(new Segment(Vector(0.5, 0.0, 2.5), Vector(-1.5, -0.5, 1.5)), 0.7);

   Node* blobScene = new DifferenceNode(blobFix, blobRessort);



    //Blobs* droites = blob->vieillissement(200);

    // Mesh droitesMesh;
    // droites->Polygonize(150, droitesMesh, Box(Vector(-2), Vector(5)));

    Mesh implicitMesh;
    blob->Polygonize(200, implicitMesh, Box(Vector(-2), Vector(5)));


    Mesh boundingBoxEdge = Mesh();
    boundingBoxEdge = boundingBoxEdge.MeshBoxWireThick(blobRessort->getBoundingBox(), 0.2);
    Box b = blobScene->getBoundingBox();
    Vector pmin = b[0];
    Vector pmax = b[1];
    printf("Taille de la box : pMin (%f, %f, %f) et pMax (%f, %f, %f) \n", pmin[0], pmin[1], pmin[2], pmax[0], pmax[1], pmax[2] );

    double nbVertexImplicitMesh = implicitMesh.Vertexes();

    //implicitMesh.Merge(boundingBoxEdge);

    std::vector<Color> combinedColors;
    combinedColors.resize(implicitMesh.Vertexes());

    // Couleurs pour le blob
    for (size_t i = 0; i < nbVertexImplicitMesh; ++i)
        combinedColors[i] = Color(0.8, 0.8, 0.8);

    // Couleurs pour la boîte (semi-transparente)
    for (size_t i = nbVertexImplicitMesh; i < implicitMesh.Vertexes(); ++i)
        combinedColors[i] = Color(1.0, 0.0, 0.0);

    meshColor = MeshColor(implicitMesh, combinedColors, implicitMesh.VertexIndexes());

    auto fin = std::chrono::high_resolution_clock::now();

    auto duree = std::chrono::duration_cast<std::chrono::microseconds>(fin - debut);
    std::cout << "Temps d'execution : " << duree.count() << " microsecondes\n";

    std::chrono::duration<double> duree_sec = duree;
    auto duree_ms = std::chrono::duration_cast<std::chrono::milliseconds>(duree);

    std::cout << "Temps d'execution : " << duree_ms.count() << " millisecondes\n";
    std::cout << "Temps d'execution : " << duree_sec.count() << " secondes\n";
    UpdateGeometry();



    // std::vector<Color> cols;
    // cols.resize(implicitMesh.Vertexes());
    // for (size_t i = 0; i < cols.size(); i++)
    //     cols[i] = Color(0.8, 0.8, 0.8);

    // meshColor = MeshColor(implicitMesh, cols, implicitMesh.VertexIndexes());

    // UpdateGeometry();
}


void MainWindow::VieillissementExample(){
    auto debut = std::chrono::high_resolution_clock::now();
    Blobs* blob = new Blobs();

    blob->addBlob(new Point(Vector(0.5, 0.0, 1.5)), 3.5);
    blob->addBlob(new Point(Vector(0.0, 1.0, -1.5)), 2.3);

    Box b = blob->getBoundingBox();
    Mesh boundingBoxEdge = Mesh();
    boundingBoxEdge = boundingBoxEdge.MeshBoxWireThick(b, 0.2);
    Vector pmin = b[0];
    Vector pmax = b[1];

    Blobs* droites = blob->vieillissement(400);

    Mesh droitesMesh;
    droites->Polygonize(120, droitesMesh, b);

    Mesh implicitMesh;
    blob->Polygonize(120, implicitMesh, b);

    double nbVertexImplicitMesh = implicitMesh.Vertexes();

    //implicitMesh.Merge(boundingBoxEdge);

    std::vector<Color> combinedColors;
    combinedColors.resize(implicitMesh.Vertexes());

    // Couleurs pour le blob
    for (size_t i = 0; i < nbVertexImplicitMesh; ++i)
        combinedColors[i] = Color(0.8, 0.8, 0.8);

    // Couleurs pour la boîte (semi-transparente)
    for (size_t i = nbVertexImplicitMesh; i < implicitMesh.Vertexes(); ++i)
        combinedColors[i] = Color(1.0, 0.0, 0.0);

    meshColor = MeshColor(implicitMesh, combinedColors, implicitMesh.VertexIndexes());

    auto fin = std::chrono::high_resolution_clock::now();

    auto duree = std::chrono::duration_cast<std::chrono::microseconds>(fin - debut);
    std::cout << "Temps d'execution : " << duree.count() << " microsecondes\n";

    std::chrono::duration<double> duree_sec = duree;
    auto duree_ms = std::chrono::duration_cast<std::chrono::milliseconds>(duree);

    std::cout << "Temps d'execution : " << duree_ms.count() << " millisecondes\n";
    std::cout << "Temps d'execution : " << duree_sec.count() << " secondes\n";
    UpdateGeometry();
}



void MainWindow::MultiBlobExample(){

    auto debut = std::chrono::high_resolution_clock::now();
    Box box = Box(3.0);

    Blobs* blob = new Blobs();
    for(int i = 0; i<15; i++){
        static std::random_device rd;
        static std::mt19937 gen(rd());
        std::uniform_real_distribution<> dis_ray(0.5, 3);
        Vector point = box.randomInsideVector();
        //Vector dir = random_direction();
        blob->addBlob(new Point(point), dis_ray(gen));
    }


    Mesh boundingBoxEdge = Mesh();
    Box b = blob->getBoundingBox();
    boundingBoxEdge = boundingBoxEdge.MeshBoxWireThick(b, 0.2);


    Mesh implicitMesh;
    blob->Polygonize(200, implicitMesh, b);

    double nbVertexImplicitMesh = implicitMesh.Vertexes();

    implicitMesh.Merge(boundingBoxEdge);

    std::vector<Color> combinedColors;
    combinedColors.resize(implicitMesh.Vertexes());

    // Couleurs pour le blob
    for (size_t i = 0; i < nbVertexImplicitMesh; ++i)
        combinedColors[i] = Color(0.8, 0.8, 0.8);

    // Couleurs pour la boîte (semi-transparente)
    for (size_t i = nbVertexImplicitMesh; i < implicitMesh.Vertexes(); ++i)
        combinedColors[i] = Color(1.0, 0.0, 0.0);

    meshColor = MeshColor(implicitMesh, combinedColors, implicitMesh.VertexIndexes());
    auto fin = std::chrono::high_resolution_clock::now();

    auto duree = std::chrono::duration_cast<std::chrono::microseconds>(fin - debut);
    std::cout << "Temps d'execution : " << duree.count() << " microsecondes\n";

    std::chrono::duration<double> duree_sec = duree;
    auto duree_ms = std::chrono::duration_cast<std::chrono::milliseconds>(duree);

    std::cout << "Temps d'execution : " << duree_ms.count() << " millisecondes\n";
    std::cout << "Temps d'execution : " << duree_sec.count() << " secondes\n";
    UpdateGeometry();
}


void MainWindow::MultiBlobSegExample(){

    auto debut = std::chrono::high_resolution_clock::now();
    Box box = Box(4.0);

    Blobs* blob = new Blobs();
    for(int i = 0; i<50; i++){
        static std::random_device rd;
        static std::mt19937 gen(rd());
        std::uniform_real_distribution<> dis_ray(0.4, 1.0);
        Vector p1 = box.randomInsideVector();
        Vector p2 = box.randomInsideVector();
        //Vector dir = random_direction();
        blob->addBlob(new Segment(p1, p2), dis_ray(gen));
    }


    Mesh implicitMesh;
    blob->Polygonize(200, implicitMesh, Box(Vector(-6), Vector(6)));

    double nbVertexImplicitMesh = implicitMesh.Vertexes();

    //implicitMesh.Merge(boxMesh);

    std::vector<Color> combinedColors;
    combinedColors.resize(implicitMesh.Vertexes());

    // Couleurs pour le blob
    for (size_t i = 0; i < nbVertexImplicitMesh; ++i)
        combinedColors[i] = Color(0.8, 0.8, 0.8);

    // Couleurs pour la boîte (semi-transparente)
    for (size_t i = nbVertexImplicitMesh; i < implicitMesh.Vertexes(); ++i)
        combinedColors[i] = Color(1.0, 0.0, 0.0);

    meshColor = MeshColor(implicitMesh, combinedColors, implicitMesh.VertexIndexes());
    auto fin = std::chrono::high_resolution_clock::now();

    auto duree = std::chrono::duration_cast<std::chrono::microseconds>(fin - debut);
    std::cout << "Temps d'execution : " << duree.count() << " microsecondes\n";

    std::chrono::duration<double> duree_sec = duree;
    auto duree_ms = std::chrono::duration_cast<std::chrono::milliseconds>(duree);

    std::cout << "Temps d'execution : " << duree_ms.count() << " millisecondes\n";
    std::cout << "Temps d'execution : " << duree_sec.count() << " secondes\n";
    UpdateGeometry();
}


void MainWindow::UpdateBlobs(){

    //printf("je met à jour les blobs ");
    if (!blobs) return;

    Vector boxMin(-3);
    Vector boxMax(3);
    for (size_t i = 0; i < blobs->primitives.size(); ++i) {
        auto& prim = blobs->primitives[i];
        auto& vitesse = blobs->vitesses[i];
        if (Point* p = dynamic_cast<Point*>(prim)) {
            // Générer un facteur de direction aléatoire entre -1 et 1

            p->center += vitesse;
            // rebond sur les murs de la boîte
            if (p->center[0] < boxMin[0] || p->center[0] > boxMax[0]) vitesse[0] *= -1;
            if (p->center[1] < boxMin[1] || p->center[1] > boxMax[1]) vitesse[1] *= -1;
            if (p->center[2] < boxMin[2] || p->center[2] > boxMax[2]) vitesse[2] *= -1;
        }
        else if (Segment* s = dynamic_cast<Segment*>(prim)) {
            s->a += vitesse;
            s->b += vitesse;
            if ((s->a[0] < boxMin[0] || s->a[0] > boxMax[0]) && (s->b[0] < boxMin[0] || s->b[0] > boxMax[0])) vitesse[0] *= -1;
            if ((s->a[1] < boxMin[1] || s->a[1] > boxMax[1]) && (s->b[1] < boxMin[1] || s->b[1] > boxMax[1])) vitesse[1] *= -1;
            if ((s->a[2] < boxMin[2] || s->a[2] > boxMax[2]) && (s->b[2] < boxMin[2] || s->b[2] > boxMax[2])) vitesse[2] *= -1;
        }
    }

    Mesh implicitMesh;
    blobs->Polygonize(100, implicitMesh, Box(Vector(-3), Vector(3)));

    std::vector<Color> cols;
    cols.resize(implicitMesh.Vertexes());
    for (size_t i = 0; i < cols.size(); i++)
        cols[i] = Color(0.8, 0.8, 0.8);

    meshColor = MeshColor(implicitMesh, cols, implicitMesh.VertexIndexes());
    UpdateGeometry();
}

void MainWindow::initBlobs(){
    printf("j'init les blobs");
    if (blobs) delete blobs;

    const int N = uiw->nbPointBlob->value(); // nombre de points
    const int M = uiw->nbSegmentBlob->value(); // nombre de segments
    if(N == 0 && M == 0)
        return;

    blobs = new Blobs();


    // Création des points
    for (int i = 0; i < N; i++) {
        Vector pos((rand()%100)/50.0 - 1,
                   (rand()%100)/50.0 - 1,
                   (rand()%100)/50.0 - 1);
        blobs->addBlob(new Point(pos), 1.5);
    }

    // Création des segments
    for (int j = 0; j < M; j++) {
        Vector a((rand()%100)/50.0 - 1,
                 (rand()%100)/50.0 - 1,
                 (rand()%100)/50.0 - 1);
        Vector b((rand()%100)/50.0 - 1,
                 (rand()%100)/50.0 - 1,
                 (rand()%100)/50.0 - 1);
        blobs->addBlob(new Segment(a,b), 1.0);
    }

    // =======================  Helix 3 tours (omega=2π, v=1.5)  =======================

    // Segment 1 : t ∈ [0,1] local
    Quadrique* qx1 = new Quadrique(-0.828427124746, -0.171572875254, 1);
    Quadrique* qy1 = new Quadrique(-0.828427124746, 1.82842712475, 0);
    Quadrique* qz1 = new Quadrique(0, 0.375, 0);
    QuadriqueCurve* seg1 = new QuadriqueCurve(qx1, qy1, qz1);

    // Segment 2 : t ∈ [0,1] local
    Quadrique* qx2 = new Quadrique(0.828427124746, -1.82842712475, 6.12323399574e-17);
    Quadrique* qy2 = new Quadrique(-0.828427124746, -0.171572875254, 1);
    Quadrique* qz2 = new Quadrique(0, 0.375, 0.375);
    QuadriqueCurve* seg2 = new QuadriqueCurve(qx2, qy2, qz2);

    // Segment 3 : t ∈ [0,1] local
    Quadrique* qx3 = new Quadrique(0.828427124746, 0.171572875254, -1);
    Quadrique* qy3 = new Quadrique(0.828427124746, -1.82842712475, 1.22464679915e-16);
    Quadrique* qz3 = new Quadrique(0, 0.375, 0.75);
    QuadriqueCurve* seg3 = new QuadriqueCurve(qx3, qy3, qz3);

    // Segment 4 : t ∈ [0,1] local
    Quadrique* qx4 = new Quadrique(-0.828427124746, 1.82842712475, -1.83697019872e-16);
    Quadrique* qy4 = new Quadrique(0.828427124746, 0.171572875254, -1);
    Quadrique* qz4 = new Quadrique(0, 0.375, 1.125);
    QuadriqueCurve* seg4 = new QuadriqueCurve(qx4, qy4, qz4);

    // Segment 5 : t ∈ [0,1] local
    Quadrique* qx5 = new Quadrique(-0.828427124746, -0.171572875254, 1);
    Quadrique* qy5 = new Quadrique(-0.828427124746, 1.82842712475, -2.44929359829e-16);
    Quadrique* qz5 = new Quadrique(0, 0.375, 1.5);
    QuadriqueCurve* seg5 = new QuadriqueCurve(qx5, qy5, qz5);

    // Segment 6 : t ∈ [0,1] local
    Quadrique* qx6 = new Quadrique(0.828427124746, -1.82842712475, 3.06161699787e-16);
    Quadrique* qy6 = new Quadrique(-0.828427124746, -0.171572875254, 1);
    Quadrique* qz6 = new Quadrique(0, 0.375, 1.875);
    QuadriqueCurve* seg6 = new QuadriqueCurve(qx6, qy6, qz6);

    // Segment 7 : t ∈ [0,1] local
    Quadrique* qx7 = new Quadrique(0.828427124746, 0.171572875254, -1);
    Quadrique* qy7 = new Quadrique(0.828427124746, -1.82842712475, 3.67394039744e-16);
    Quadrique* qz7 = new Quadrique(0, 0.375, 2.25);
    QuadriqueCurve* seg7 = new QuadriqueCurve(qx7, qy7, qz7);

    // Segment 8 : t ∈ [0,1] local
    Quadrique* qx8 = new Quadrique(-0.828427124746, 1.82842712475, -4.89858719659e-16);
    Quadrique* qy8 = new Quadrique(0.828427124746, 0.171572875254, -1);
    Quadrique* qz8 = new Quadrique(0, 0.375, 2.625);
    QuadriqueCurve* seg8 = new QuadriqueCurve(qx8, qy8, qz8);

    // Segment 9 : t ∈ [0,1] local
    Quadrique* qx9 = new Quadrique(-0.828427124746, -0.171572875254, 1);
    Quadrique* qy9 = new Quadrique(-0.828427124746, 1.82842712475, -6.12323399574e-16);
    Quadrique* qz9 = new Quadrique(0, 0.375, 3.0);
    QuadriqueCurve* seg9 = new QuadriqueCurve(qx9, qy9, qz9);

    // Segment 10 : t ∈ [0,1] local
    Quadrique* qx10 = new Quadrique(0.828427124746, -1.82842712475, 6.12323399574e-16);
    Quadrique* qy10 = new Quadrique(-0.828427124746, -0.171572875254, 1);
    Quadrique* qz10 = new Quadrique(0, 0.375, 3.375);
    QuadriqueCurve* seg10 = new QuadriqueCurve(qx10, qy10, qz10);

    // Segment 11 : t ∈ [0,1] local
    Quadrique* qx11 = new Quadrique(0.828427124746, 0.171572875254, -1);
    Quadrique* qy11 = new Quadrique(0.828427124746, -1.82842712475, 7.34788079488e-16);
    Quadrique* qz11 = new Quadrique(0, 0.375, 3.75);
    QuadriqueCurve* seg11 = new QuadriqueCurve(qx11, qy11, qz11);

    // Segment 12 : t ∈ [0,1] local
    Quadrique* qx12 = new Quadrique(-0.828427124746, 1.82842712475, -8.57252759403e-16);
    Quadrique* qy12 = new Quadrique(0.828427124746, 0.171572875254, -1);
    Quadrique* qz12 = new Quadrique(0, 0.375, 4.125);
    QuadriqueCurve* seg12 = new QuadriqueCurve(qx12, qy12, qz12);

    // =======================  Fin des 12 segments  =======================


    float rayon = 2.0;
    blobs->addBlob(seg1, rayon);
    blobs->addBlob(seg2, rayon);
    blobs->addBlob(seg3, rayon);
    blobs->addBlob(seg4, rayon);
    blobs->addBlob(seg5, rayon);
    blobs->addBlob(seg6, rayon);
    blobs->addBlob(seg7, rayon);
    blobs->addBlob(seg8, rayon);
    blobs->addBlob(seg9, rayon);
    blobs->addBlob(seg10, rayon);
    blobs->addBlob(seg11, rayon);
    blobs->addBlob(seg12, rayon);

    UpdateBlobs();
}

void MainWindow::UpdateGeometry()
{
	meshWidget->ClearAll();
	meshWidget->AddMesh("BoxMesh", meshColor);

    uiw->lineEdit->setText(QString::number(meshColor.Vertexes()));
    uiw->lineEdit_2->setText(QString::number(meshColor.Triangles()));

	UpdateMaterial();
}

void MainWindow::UpdateMaterial()
{
    meshWidget->UseWireframeGlobal(uiw->wireframe->isChecked());

    if (uiw->radioShadingButton_1->isChecked())
		meshWidget->SetMaterialGlobal(MeshMaterial::Normal);
	else
		meshWidget->SetMaterialGlobal(MeshMaterial::Color);
}


void MainWindow::ResetCamera()
{
	meshWidget->SetCamera(Camera(Vector(-10.0), Vector(0.0)));
}
