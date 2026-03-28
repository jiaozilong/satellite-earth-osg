/**
 * Satellite Orbit Visualization using OpenSceneGraph
 * 
 * A simple visualization of a cube (satellite) orbiting around a sphere (Earth)
 */

#include <osgDB/ReadFile>
#include <osgDB/WriteFile>
#include <osgViewer/Viewer>
#include <osgViewer/ViewerEventHandlers>
#include <osg/MatrixTransform>
#include <osg/ShapeDrawable>
#include <osg/Material>
#include <osg/Light>
#include <osg/LightSource>
#include <osg/PositionAttitudeTransform>
#include <osg/AnimationPath>
#include <osg/LineWidth>
#include <osgGA/TrackballManipulator>
#include <iostream>
#include <cmath>

// Create Earth as a sphere with texture or blue color
osg::ref_ptr<osg::Node> createEarth()
{
    // Create a sphere for Earth
    osg::ref_ptr<osg::Sphere> earthSphere = new osg::Sphere(osg::Vec3(0, 0, 0), 2.0);
    osg::ref_ptr<osg::ShapeDrawable> earthShape = new osg::ShapeDrawable(earthSphere);
    
    // Create Earth geode
    osg::ref_ptr<osg::Geode> earthGeode = new osg::Geode();
    earthGeode->addDrawable(earthShape);
    
    // Create blue Earth material
    osg::ref_ptr<osg::Material> earthMaterial = new osg::Material();
    earthMaterial->setDiffuse(osg::Material::FRONT_AND_BACK, osg::Vec4(0.1, 0.3, 0.8, 1.0));  // Blue color
    earthMaterial->setSpecular(osg::Material::FRONT_AND_BACK, osg::Vec4(0.5, 0.5, 0.5, 1.0));
    earthMaterial->setShininess(osg::Material::FRONT_AND_BACK, 25.0f);
    earthGeode->getOrCreateStateSet()->setAttributeAndModes(earthMaterial);
    
    return earthGeode;
}

// Create satellite as a cube
osg::ref_ptr<osg::Node> createSatellite()
{
    // Create a cube (box) for satellite
    osg::ref_ptr<osg::Box> satelliteBox = new osg::Box(osg::Vec3(0, 0, 0), 0.4);
    osg::ref_ptr<osg::ShapeDrawable> satelliteShape = new osg::ShapeDrawable(satelliteBox);
    
    // Create satellite geode
    osg::ref_ptr<osg::Geode> satelliteGeode = new osg::Geode();
    satelliteGeode->addDrawable(satelliteShape);
    
    // Create silver/gray satellite material
    osg::ref_ptr<osg::Material> satelliteMaterial = new osg::Material();
    satelliteMaterial->setDiffuse(osg::Material::FRONT_AND_BACK, osg::Vec4(0.7, 0.7, 0.7, 1.0));  // Gray color
    satelliteMaterial->setSpecular(osg::Material::FRONT_AND_BACK, osg::Vec4(1.0, 1.0, 1.0, 1.0));
    satelliteMaterial->setShininess(osg::Material::FRONT_AND_BACK, 100.0f);
    satelliteGeode->getOrCreateStateSet()->setAttributeAndModes(satelliteMaterial);
    
    return satelliteGeode;
}

// Create orbit path visualization
osg::ref_ptr<osg::Node> createOrbitPath(double radius)
{
    osg::ref_ptr<osg::Geometry> orbitGeometry = new osg::Geometry();
    
    osg::ref_ptr<osg::Vec3Array> vertices = new osg::Vec3Array();
    const int numSegments = 64;
    
    for (int i = 0; i <= numSegments; ++i)
    {
        double angle = 2.0 * osg::PI * i / numSegments;
        double x = radius * cos(angle);
        double y = radius * sin(angle);
        vertices->push_back(osg::Vec3(x, y, 0));
    }
    
    orbitGeometry->setVertexArray(vertices);
    
    // Set color array
    osg::ref_ptr<osg::Vec4Array> colors = new osg::Vec4Array();
    colors->push_back(osg::Vec4(1.0, 1.0, 1.0, 0.5));  // White with transparency
    orbitGeometry->setColorArray(colors, osg::Array::BIND_OVERALL);
    
    // Set primitive set
    osg::ref_ptr<osg::DrawArrays> drawArrays = 
        new osg::DrawArrays(osg::PrimitiveSet::LINE_LOOP, 0, numSegments + 1);
    orbitGeometry->addPrimitiveSet(drawArrays);
    
    // Create state set for transparency
    osg::ref_ptr<osg::StateSet> stateSet = orbitGeometry->getOrCreateStateSet();
    osg::ref_ptr<osg::LineWidth> lineWidth = new osg::LineWidth(2.0f);
    stateSet->setAttributeAndModes(lineWidth);
    stateSet->setMode(GL_LIGHTING, osg::StateAttribute::OFF);
    
    osg::ref_ptr<osg::Geode> orbitGeode = new osg::Geode();
    orbitGeode->addDrawable(orbitGeometry);
    
    return orbitGeode;
}

// Create the satellite with animation path
osg::ref_ptr<osg::PositionAttitudeTransform> createSatelliteWithOrbit(double orbitRadius, double orbitPeriod)
{
    // Create the satellite node
    osg::ref_ptr<osg::PositionAttitudeTransform> satelliteTransform = new osg::PositionAttitudeTransform();
    satelliteTransform->addChild(createSatellite());
    
    // Create animation path for orbital motion
    osg::ref_ptr<osg::AnimationPath> animationPath = new osg::AnimationPath();
    animationPath->setLoopMode(osg::AnimationPath::LOOP);
    
    const int numSamples = 120;
    double time = 0.0;
    double deltaTime = orbitPeriod / numSamples;
    
    for (int i = 0; i < numSamples; ++i)
    {
        double angle = 2.0 * osg::PI * i / numSamples;
        double x = orbitRadius * cos(angle);
        double y = orbitRadius * sin(angle);
        
        // Add sample point: position at (x, y, 0), no rotation
        osg::AnimationPath::ControlPoint cp(
            osg::Vec3(x, y, 0),
            osg::Quat(0, osg::Vec3(1, 0, 0))  // No rotation
        );
        animationPath->insert(time, cp);
        
        time += deltaTime;
    }
    
    satelliteTransform->setUpdateCallback(
        new osg::AnimationPathCallback(animationPath, 0.0, 1.0)
    );
    
    return satelliteTransform;
}

// Create scene with Earth, satellite, and orbit
osg::ref_ptr<osg::Group> createScene()
{
    osg::ref_ptr<osg::Group> root = new osg::Group();
    
    // Add Earth at the center
    root->addChild(createEarth());
    
    // Add orbit path
    const double orbitRadius = 5.0;
    root->addChild(createOrbitPath(orbitRadius));
    
    // Add orbiting satellite (period = 10 seconds)
    root->addChild(createSatelliteWithOrbit(orbitRadius, 10.0));
    
    // Add light source
    osg::ref_ptr<osg::LightSource> lightSource = new osg::LightSource();
    osg::ref_ptr<osg::Light> light = new osg::Light();
    light->setLightNum(0);
    light->setPosition(osg::Vec4(10.0, 10.0, 10.0, 1.0));  // Light position
    light->setDiffuse(osg::Vec4(1.0, 1.0, 1.0, 1.0));
    light->setSpecular(osg::Vec4(1.0, 1.0, 1.0, 1.0));
    lightSource->setLight(light);
    root->addChild(lightSource);
    
    return root;
}

int main(int argc, char** argv)
{
    // Create viewer
    osgViewer::Viewer viewer;
    
    // Create scene
    osg::ref_ptr<osg::Group> scene = createScene();
    viewer.setSceneData(scene);
    
    // Set up camera manipulator
    osg::ref_ptr<osgGA::TrackballManipulator> cameraManipulator = 
        new osgGA::TrackballManipulator();
    viewer.setCameraManipulator(cameraManipulator.get());
    
    // Set initial camera position
    cameraManipulator->setHomePosition(
        osg::Vec3(0, -15, 8),  // Eye position
        osg::Vec3(0, 0, 0),    // LookAt center
        osg::Vec3(0, 0, 1)     // Up vector
    );
    cameraManipulator->home(0);
    
    // Add stats handler
    viewer.addEventHandler(new osgViewer::StatsHandler());
    
    // Add window size handler
    viewer.addEventHandler(new osgViewer::WindowSizeHandler());
    
    // Print instructions
    std::cout << "========================================" << std::endl;
    std::cout << "  Satellite Orbit Visualization" << std::endl;
    std::cout << "  Using OpenSceneGraph" << std::endl;
    std::cout << "========================================" << std::endl;
    std::cout << "Controls:" << std::endl;
    std::cout << "  Left Mouse: Rotate view" << std::endl;
    std::cout << "  Right Mouse: Zoom" << std::endl;
    std::cout << "  Middle Mouse: Pan" << std::endl;
    std::cout << "  Space: Reset view" << std::endl;
    std::cout << "  Esc: Exit" << std::endl;
    std::cout << "========================================" << std::endl;
    std::cout << "Blue sphere: Earth" << std::endl;
    std::cout << "Gray cube: Satellite (orbits in 10s)" << std::endl;
    std::cout << "White ring: Orbit path" << std::endl;
    std::cout << "========================================" << std::endl;
    
    // Run viewer
    return viewer.run();
}