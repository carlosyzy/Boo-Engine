#include "screen.h"
#include "log.h"
#include "core/game.h"
namespace Boo
{
    Screen::Screen()
    {
        this->_logicalWidth = 0;
        this->_logicalHeight = 0;
        this->_physicalWidth = 0;
        this->_physicalHeight = 0;
        this->_designWidth = 100;
        this->_designHeight = 100;
        this->_hasFrameTransformFlag = true;
        this->_designFitMode = UIDesignFitMode::None;
        this->_designFitPhysicalMat = Mat4::identity();
    }
    void Screen::resizeLogical(int width, int height)
    {
        LOGI("[Boo:Screen]::resizeLogical width:%d,height:%d", width, height);
        if(this->_logicalWidth == width && this->_logicalHeight == height){
            return;
        }
        this->_logicalWidth = width;
        this->_logicalHeight = height;
        this->_hasFrameTransformFlag = true;
        this->_updateLogicalFitDesignMat();
    }
    void Screen::resizePhysical(int width, int height)
    {
        LOGI("[Boo:Screen]::resizePhysical width:%d,height:%d", width, height);
        if(this->_physicalWidth == width && this->_physicalHeight == height){
            return;
        }
        this->_physicalWidth = width;
        this->_physicalHeight = height;
        this->_hasFrameTransformFlag = true;
        this->_updateDesignFitPhysicalMat();
    }
    void Screen::resizeDesign(int width, int height)
    {
        LOGI("[Boo:Screen]::resizeDesign width:%d,height:%d", width, height);
        if(this->_designWidth == width && this->_designHeight == height){
            return;
        }
        this->_designWidth = width;
        this->_designHeight = height;
        this->_hasFrameTransformFlag = true;
        this->_updateDesignFitPhysicalMat();
        this->_updateLogicalFitDesignMat();
    }
    void Screen::setDesignFitMode(UIDesignFitMode fitMode)
    {
        this->_designFitMode = fitMode;
        this->_hasFrameTransformFlag = true;
        this->_updateDesignFitPhysicalMat();
        this->_updateLogicalFitDesignMat();
    }
    void Screen::_updateDesignFitPhysicalMat()
    {
        if (this->_physicalWidth <= 0 || this->_physicalHeight <= 0 || this->_designWidth <= 0 || this->_designHeight <= 0)
        {
            return;
        }
        this->_designFitPhysicalMat = Mat4::identity();
        float scaleX = 1.0f;
        float scaleY = 1.0f;
        if (this->_designFitMode == UIDesignFitMode::None)
        {
            scaleX = 1.0f;
            scaleY = 1.0f;
        }
        else if (this->_designFitMode == UIDesignFitMode::Width)
        {
            scaleX = this->_physicalWidth / (float)this->_designWidth;
            scaleY = scaleX;
        }
        else if (this->_designFitMode == UIDesignFitMode::Height)
        {
            scaleY = this->_physicalHeight / (float)this->_designHeight;
            scaleX = scaleY;
        }
        else if (this->_designFitMode == UIDesignFitMode::Full)
        {
            scaleX = this->_physicalWidth / (float)this->_designWidth;
            scaleY = this->_physicalHeight / (float)this->_designHeight;
        }
        this->_designFitPhysicalMat.setM0(scaleX);
        this->_designFitPhysicalMat.setM5(scaleY);
        this->_designFitPhysicalMat.setM10(1.0f);
        
    }
    void Screen::_updateLogicalFitDesignMat(){

        if (this->_logicalWidth <= 0 || this->_logicalHeight <= 0 || this->_designWidth <= 0 || this->_designHeight <= 0)
        {
            return;
        }
        this->_logicalFitDesignMat = Mat4::identity();
        float scaleX = 1.0f;
        float scaleY = 1.0f;
        if (this->_designFitMode == UIDesignFitMode::None)
        {
            scaleX = 1.0f;
            scaleY = 1.0f;
        }
        else if (this->_designFitMode == UIDesignFitMode::Width)
        {
            scaleX = this->_designWidth / (float)this->_logicalWidth;
            scaleY = scaleX;
        }
        else if (this->_designFitMode == UIDesignFitMode::Height)
        {
            scaleY = this->_designHeight / (float)this->_logicalHeight;
            scaleX = scaleY;
        }
        else if (this->_designFitMode == UIDesignFitMode::Full)
        {
            scaleX = this->_designWidth / (float)this->_logicalWidth;
            scaleY = this->_designHeight / (float)this->_logicalHeight;
        }
        this->_logicalFitDesignMat.setM0(scaleX);
        this->_logicalFitDesignMat.setM5(scaleY);
        this->_logicalFitDesignMat.setM10(1.0f);
    }
    bool Screen::hasFrameTransformFlag() const
    {
        return this->_hasFrameTransformFlag;
    }

    void Screen::clearFrameTransformFlag()
    {
        this->_hasFrameTransformFlag = false;
    }



    UIDesignFitMode Screen::getDesignFitMode() const
    {
        return this->_designFitMode;
    }
    int Screen::getLogicalWidth() const
    {
        return this->_logicalWidth;
    }
    int Screen::getLogicalHeight() const
    {
        return this->_logicalHeight;
    }
    int Screen::getPhysicalWidth() const
    {
        return this->_physicalWidth;
    }
    int Screen::getPhysicalHeight() const
    {
        return this->_physicalHeight;
    }
    int Screen::getDesignWidth() const
    {
        return this->_designWidth;
    }
    int Screen::getDesignHeight() const
    {
        return this->_designHeight;
    }
    Mat4& Screen::getDesignFitPhysicalMatrix()
    {
        return this->_designFitPhysicalMat;
    }
    Mat4& Screen::getLogicalFitDesignMatrix()
    {
        return this->_logicalFitDesignMat;
    }



    Screen::~Screen()
    {
    }
} // namespace Boo