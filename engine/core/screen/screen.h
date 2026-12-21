#pragma once
#include "core/math/mat4.h"
namespace Boo
{
    enum class UIDesignFitMode;
    class Screen
    {
    private:
        bool _hasFrameTransformFlag;
        /**
         * @brief 适配模式
         */
        UIDesignFitMode _designFitMode;
        /**
         * @brief 设计适配物理矩阵
         */
        Mat4 _designFitPhysicalMat;
        /**
         * @brief 逻辑适配设计矩阵
         */
        Mat4 _logicalFitDesignMat;
        /**
         * 逻辑像素尺寸
         */
        int _logicalWidth;
        int _logicalHeight;
        /**
         * 物理像素尺寸
         */
        int _physicalWidth;
        int _physicalHeight;
        /**
         * 设计像素尺寸
         */
        int _designWidth;
        int _designHeight;

        void _updateDesignFitPhysicalMat();
        void _updateLogicalFitDesignMat();
    public:
        Screen();
        /**
         * @brief 适配模式
         * @param fitMode 
         */
        void setDesignFitMode(UIDesignFitMode fitMode);
        /**
         * @brief 适配模式
         * @return UIDesignFitMode 
         */
        UIDesignFitMode getDesignFitMode() const;
        /**
         * @brief 逻辑像素尺寸
         * @param width
         * @param height
         */
        void resizeLogical(int width, int height);
        /**
         * @brief 物理像素尺寸
         * @param width
         * @param height
         */
        void resizePhysical(int width, int height);
        /**
         * @brief 设计像素尺寸
         * @param width
         * @param height
         */
        void resizeDesign(int width, int height);
        /**
         * @brief 设计适配物理矩阵
         * @return Mat4& 
         */
        Mat4& getDesignFitPhysicalMatrix();
        /**
         * @brief 逻辑适配设计矩阵
         * @return Mat4& 
         */
        Mat4& getLogicalFitDesignMatrix();
        /**
         * @brief 逻辑像素尺寸
         * @return int
         */
        int getLogicalWidth() const;
        int getLogicalHeight() const;
        /**
         * @brief 物理像素尺寸
         * @return int
         */
        int getPhysicalWidth() const;
        int getPhysicalHeight() const;
        /**
         * @brief 设计像素尺寸
         * @return int
         */
        int getDesignWidth() const;
        int getDesignHeight() const;

        bool hasFrameTransformFlag() const;
        void clearFrameTransformFlag();

        ~Screen();
    };
} // namespace Boo
