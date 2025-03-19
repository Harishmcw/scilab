/*
 * Scilab ( https://www.scilab.org/ ) - This file is part of Scilab
 * Copyright (C) 2025 - 3DS - Antoine ELIAS
 *
 * For more information, see the COPYING file which you should have received
 * along with this program.
 *
 */

package org.scilab.modules.gui.bridge.browser;

import com.google.gson.Gson;
import com.google.gson.GsonBuilder;

public class BrowserMessage {

    public void gsonCanHandleNanParsing() {
        FloatContainer container = new FloatContainer(Float.NEGATIVE_INFINITY);
        Gson gson = new GsonBuilder().serializeSpecialFloatingPointValues().create();
        String jsonString = gson.toJson(container);//{"includedFloat":NaN}
        System.out.println(jsonString);
        FloatContainer parsedBackContainer = gson.fromJson(jsonString, FloatContainer.class);
    }}
