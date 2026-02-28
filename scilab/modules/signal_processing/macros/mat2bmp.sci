// Author: Ph.Muehlmann
// Scilab 2025.0.0
// Date of creation: 02.03.2025
// Copyright (C) 2025
//
// PURPOSE:     export a (:,:,3) hypermatrix to a RGB bitmap file
//
// BACKGROUND:  excercise out of interest
//
// INPUT:       filename, hypermatix
//  
// OUTPUT:      saves an image in form of an RGB 24bit bitmap header, 
//

function [err] = mat2bmp(varargin)
    
    err = 0;
    [lhs,rhs]=argn();
    
    if(rhs <> 2)
        error('wrong nr of input variables. Expect 2: (filepath , pxMat).');
    end
    
    filename    = varargin(1);
    pxMat       = varargin(2);
    
    if(type(filename) <> 10)
        err = -10;
        error('input argument 1 must be a string');
    end
    
    if( (type(pxMat) ~= 1) && (type(pxMat) ~= 8))
        err = -11;
        error('input argument 2 must be a hypermatrix of type uint8 or double');
    end
    
    
    [height, width, nrCh] = size(pxMat);
    
    if nrCh <> 3 then
        err = -10;
        error("Input image must be a 3-channel (RGB) hypermatrix.");
    end


    [fd, err] = mopen(filename,'wb');
    
    if(err ~= 0) then
        mclose(fd);
        error('Could not open bitmap file for writing. mopen returns %d\n',err);
    end
    

    // BMP Header (54 bytes)
    rowSize = width * nrCh;  // Number of bytes per row (without padding)
    padding = modulo(4 - modulo(rowSize, 4), 4); // Calculate padding
    rowSizeWithPadding = rowSize + padding;
    fileSize = 54 + rowSizeWithPadding * height;
    offsetData = 54; // Pixel data starts at byte 54

    // BITMAP FILE HEADER (14 bytes)
    mputstr('B', fd);
    mputstr('M', fd);
    mput(fileSize, "ui", fd);
    mput(0, "us", fd);
    mput(0, "us", fd);
    mput(offsetData, "ui", fd);

    // DIB HEADER (40 bytes - BITMAPINFOHEADER)
    mput(40, "ui", fd);
    mput(width, "ui", fd);                          // Reserved
    mput(height, "ui", fd);                         // Reserved
    mput(1, "us", fd);                              // Planes
    mput(nrCh*8, "us", fd);                         // Bits per pixel
    mput(0, "ui", fd);                              // Compression (0 = BI_RGB)
    mput(rowSizeWithPadding * height, "ui", fd);    // Image size
    mput(2835, "ui", fd);                           // X pixels per meter
    mput(2835, "ui", fd);                           // Y pixels per meter
    mput(0, "ui", fd);                              // Colors in palette (0 = all)
    mput(0, "ui", fd);                              // Important colors (0 = all)

    // Pixel Data (BMP stores pixels in BGR format, bottom-up)
    zeroPad = zeros(1, padding); // Padding bytes

    for i = height:-1:1  // BMP stores rows bottom-up
        for j = 1:width
            pixel = pxMat(i, j, :); // Extract RGB values
            mput(uint8(pixel(3)), "uc", fd); // Blue
            mput(uint8(pixel(2)), "uc", fd); // Green
            mput(uint8(pixel(1)), "uc", fd); // Red
        end
        // Write padding bytes
        mput(uint8(zeroPad), "uc", fd);
    end

    mclose('all');
endfunction

/*
clc();
close();
// Example usage
// Create a 100x101 red image (which requires padding)
pxMat = uint8(zeros(100, 101, 3));
pxMat(1 :25, 1  :25, 1) = 255; // Red channel
pxMat(20:50, 20 :50, 2) = 255; // GReen channel
pxMat(90:100,   :,   3) = 255; // Red channel

err = mat2bmp("D:\output.bmp", pxMat);
Matplot(pxMat);
