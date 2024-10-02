/*
 * Scilab ( https://www.scilab.org/ ) - This file is part of Scilab
 * Copyright (C) 2024 - Dassault Systèmes S.E. - Vincent COUVERT
 *
 * For more information, see the COPYING file which you should have received
 * along with this program.
 *
 */

package org.scilab.modules.gui.bridge.window;

import org.flexdock.docking.DockingManager;
import org.flexdock.docking.DockingPort;
import org.flexdock.docking.defaults.DefaultDockingPort;
import org.flexdock.docking.defaults.DefaultDockingStrategy;
import org.scilab.modules.console.SciConsole;
import org.scilab.modules.gui.console.ScilabConsole;

public class SciDockingPort extends DefaultDockingPort {

    static {
        DockingManager.setDockingStrategy(SciDockingPort.class, new SciDockingStrategy());
    }

    @Override
    public void setDragInProgress(boolean inProgress) {
        super.setDragInProgress(inProgress);
        ((SciConsole) ScilabConsole.getConsole().getAsSimpleConsole()).hideBrowser(inProgress);
   }

    private static class SciDockingStrategy extends DefaultDockingStrategy {
        protected DockingPort createDockingPortImpl(DockingPort base) {
            return new SciDockingPort();
        }
    }
};

