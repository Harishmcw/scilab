// Author: Ph.Muehlmann
// Scilab 2025.0.0
// Date of creation: 01.03.2025
// Copyright (C) 2025
//
// PURPOSE:     load an BMP image using only Scilab core functions
//
// BACKGROUND:  excercise out of interest
//
// INPUT:       bitmap file path, flag (0 or 1) for img info print out
//  
// OUTPUT:      image info from bmp header, image as uint8 hypermatix of type (:,:,3)
//


// CODE
function [imgHeader, pxMat] = bmp2mat(varargin) // filePath, dispInfo
    
    err = 0;
    imgHeader = [];
    pxMat = [];
    
    [lhs,rhs]=argn();
    
    // error handling
    // start with value -10, to get distance from mopen error codes
    if( (rhs < 1) | (rhs>3) )
        err = -10;
        error('wrong nr of input variables. Expect 1 - 2: (filepath , flag).');
    end
    
    filePath = varargin(1);
    
    [fDir, fName, fExt] = fileparts(filePath);
    if(strcmp(fExt, ".bmp") ~= 0)
        err = -11;
        error('input file extension must be *.bmp ');
    end
        
    if (rhs == 1)
        dispInfo = 0;
    else
        dispInfo = varargin(2);
    end
    
    if(type(filePath) ~= 10)
        err = -12;
        error('input argument 1 must be a string');
    end
    
    if(isreal(dispInfo) == %F)
        err = -13;
        error('input argument 2 must be a real number');
    end
    
    if(type(dispInfo) ~= 1)
        err = -14;
        error('input argument 2 must be a scalar');
    end
    
    if(dispInfo < 0)
        err = -15;
        error('input argument 2 must be positive');
    elseif (dispInfo < 1)
        dispInfo = 0;
    elseif (dispInfo > 1)
        dispInfo = 1;
    end

    
    
    
    [fd, err] = mopen(filePath,'rb');

    if(err ~= 0)
        mclose(fd);
        error('Could not open bitmap. mopen returns %d\n',err);
    end
    
    // read the header
    imgHeader.signature         = string(ascii(mgeti(2, 'uc', fd))) 
    if(strcmp(imgHeader.signature,'BM') ~= 0)
        err = -16;
        error("Input image is not a bitmap file. (Wrong signature detected)");
    end
    
    
    imgHeader.fSize             = mgeti(1,'ui',fd);  // file size in bytes
    imgHeader.reserved_1        = mgeti(1,'us',fd);
    imgHeader.reserved_2        = mgeti(1,'us',fd);
    imgHeader.dataOffset        = mgeti(1,'ui',fd);

    // read the DIB header
    imgHeader.Size              = double(mgeti(1,'ui',fd));
    imgHeader.imgW              = double(mgeti(1,'ui',fd));
    imgHeader.imgH              = double( mgeti(1,'ui',fd));
    imgHeader.nrPlanes          = double(mgeti(1,'us',fd));
    imgHeader.bitCount          = double(mgeti(1,'us',fd));
    imgHeader.Compression       = double(mgeti(1,'ui',fd));

    imgHeader.imgSize           = double(mgeti(1,'ui',fd));
    imgHeader.xPxPerM           = double(mgeti(1,'ui',fd));
    imgHeader.yPxPerM           = double(mgeti(1,'ui',fd));
    imgHeader.xDPI              = imgHeader.xPxPerM / 39.375;
    imgHeader.yDPI              = imgHeader.yPxPerM / 39.375;
    imgHeader.ColorsUsed        = double(mgeti(1,'ui',fd));
    imgHeader.ColorsImportant   = double(mgeti(1,'ui',fd));

    // we skip reading a possible colour table

    // read the image pixel data
    mseek(double(imgHeader.dataOffset),fd,'set');
    imgData    = mgeti(double(imgHeader.imgSize),'uc',fd);

    mclose(fd);
    
    if(dispInfo == 1)
        printf("\n");
        printf("IMG HEADER\n");
        printf("\t file signature:\t %s\n", ascii(imgHeader.signature(:)));
        printf("\t file size [bytes]:\t %d\n", imgHeader.fSize);
        printf("\t reserved_1:\t\t %d\n", imgHeader.reserved_1);
        printf("\t reserved_2:\t\t %d\n", imgHeader.reserved_2);
        printf("\t offset:\t\t %d\n", imgHeader.dataOffset);
        printf("\n");
        printf("DIB  HEADER\n");
        printf("\t size:\t\t\t %d\n", imgHeader.Size);
        printf("\t imgW:\t\t\t %d\n", imgHeader.imgW);
        printf("\t imgH:\t\t\t %d\n", imgHeader.imgH);
        printf("\t nrPlanes:\t\t %d\n", imgHeader.nrPlanes);              // do not print, not of interest
        printf("\t bitCounts:\t\t %d\n", imgHeader.bitCount);
        printf("\t Compression:\t\t %d\n", imgHeader.Compression);        // do not print, not of interest
        printf("\t img Size [bytes]:\t %d\n", imgHeader.imgSize);               // do not print, not of interest
        printf("\t x_DPI:\t\t\t %d\n", imgHeader.xPxPerM/39.37);             // pxPerM --> DPI
        printf("\t y_DPI:\t\t\t %d\n", imgHeader.yPxPerM/39.37);
        printf("\t colors used:\t\t %d\n", imgHeader.ColorsUsed);              // do not print, not of interest
        printf("\t colors important:\t %d\n", imgHeader.ColorsImportant);    // do not print, not of interest
    end
    
    imgW = double(imgHeader.imgW);
    imgH = double(imgHeader.imgH);
    nrCh = double(imgHeader.bitCount) / 8;
   
   // search for padding
    remainer = modulo(imgW,4);  // bmp with imgW ~= mod(4) are padded to full 4 bytes/pixel
    imgData  = (matrix(imgData, nrCh*imgW + remainer, imgH))';
    
    // remove padding
    imgData = imgData(:,1:imgW*nrCh);

    // get the color channels --> BMP store pixel in B-G-R order
    B = imgData(:, 1:3:$);
    G = imgData(:, 2:3:$);
    R = imgData(:, 3:3:$);    
      
    pxMat(:,:,1) = flipdim(R,1);
    pxMat(:,:,2) = flipdim(G,1);
    pxMat(:,:,3) = flipdim(B,1);

endfunction


