/*
 * Scilab ( https://www.scilab.org/ ) - This file is part of Scilab
 * Copyright (C) 2025 - 3DS - Antoine ELIAS
 *
 * For more information, see the COPYING file which you should have received
 * along with this program.
 *
 */

package org.scilab.modules.gui.bridge.browser;

import org.cef.CefClient;
import org.cef.browser.CefBrowser;
import org.cef.browser.CefMessageRouter;
import org.cef.browser.CefMessageRouter.CefMessageRouterConfig;
import org.cef.handler.CefMessageRouterHandlerAdapter;
import org.cef.handler.CefKeyboardHandlerAdapter;
import org.cef.handler.CefLifeSpanHandlerAdapter;
import org.cef.handler.CefLoadHandlerAdapter;
import org.cef.network.CefRequest.TransitionType;
import org.cef.browser.CefFrame;
import org.cef.callback.CefQueryCallback;
import org.cef.misc.EventFlags;

import java.awt.BorderLayout;
import java.awt.Dimension;
import java.awt.event.KeyEvent;
import java.io.IOException;
import java.nio.file.Files;
import java.nio.file.Paths;

import javax.swing.JPanel;
import javax.swing.WindowConstants;
import javax.swing.BorderFactory;
import javax.swing.JFrame;

import org.scilab.modules.gui.SwingViewObject;
import org.scilab.modules.gui.events.callback.CommonCallBack;
import org.scilab.modules.gui.menubar.MenuBar;
import org.scilab.modules.gui.textbox.TextBox;
import org.scilab.modules.gui.toolbar.ToolBar;
import org.scilab.modules.gui.utils.Position;
import org.scilab.modules.gui.utils.Size;
import org.scilab.modules.gui.widget.Widget;
import org.scilab.modules.gui.SwingViewWidget;
import org.scilab.modules.gui.utils.PositionConverter;
import org.scilab.modules.gui.utils.ScilabBrowser;
import org.scilab.modules.graphic_objects.graphicObject.CallBack;

import org.scilab.modules.action_binding.InterpreterManagement;

import org.scilab.modules.commons.OS;
import org.scilab.modules.commons.ScilabConstants;

import static org.scilab.modules.graphic_objects.graphicObject.GraphicObjectProperties.__GO_UI_DEBUG__;
import static org.scilab.modules.graphic_objects.graphicObject.GraphicObjectProperties.__GO_UI_DATA__;
import static org.scilab.modules.graphic_objects.graphicObject.GraphicObjectProperties.__GO_UI_URL__;
import static org.scilab.modules.graphic_objects.graphicObject.GraphicObjectProperties.__GO_CALLBACK__;
import static org.scilab.modules.graphic_objects.graphicObject.GraphicObjectProperties.__GO_CALLBACKTYPE__;

public class SwingScilabBrowser extends JPanel implements SwingViewObject, Widget {

    private String callback;
    private Integer callbackType;
    private Integer uid;
    private CefClient client_;
    private CefBrowser browser_;
    private JFrame devToolsDialog;
    private Boolean debug;
    private String url = "";
    private String helpers;

    public SwingScilabBrowser() {
        client_ = ScilabBrowser.get();
        browser_ = client_.createBrowser(url, false, false);
        setBorder(BorderFactory.createEmptyBorder(0, 0, 0, 0));
        setLayout(new BorderLayout(0, 0));
        setPreferredSize(new Dimension(10, 10));
        add(browser_.getUIComponent(), BorderLayout.CENTER);

        client_.addMessageRouter(CefMessageRouter.create(new CefMessageRouterConfig("Scilab", "ScilabAbort"), new CefMessageRouterHandlerAdapter() {
            public boolean onQuery(CefBrowser browser_, CefFrame frame, long queryId, String request, boolean persistent, CefQueryCallback callback) {
                //System.out.printf("onQuery: %s\n", request);
                callback.success(String.valueOf(queryId));
                return ExecuteCallBack(request, queryId) == 0;
            }
        }));

        client_.addKeyboardHandler(new CefKeyboardHandlerAdapter() {
            @Override
            public boolean onKeyEvent(CefBrowser browser, CefKeyEvent event) {
                boolean isMac = OS.get() == OS.MAC;
                boolean isCTRL = isMac == false && (event.modifiers & EventFlags.EVENTFLAG_CONTROL_DOWN) == EventFlags.EVENTFLAG_CONTROL_DOWN;
                boolean isCOMMAND = isMac && (event.modifiers & EventFlags.EVENTFLAG_COMMAND_DOWN) == EventFlags.EVENTFLAG_COMMAND_DOWN;
                boolean isSHIFT = (event.modifiers & EventFlags.EVENTFLAG_SHIFT_DOWN) == EventFlags.EVENTFLAG_SHIFT_DOWN;

                if (event.type == CefKeyEvent.EventType.KEYEVENT_RAWKEYDOWN)
                {
                    switch (event.windows_key_code) {
                        case KeyEvent.VK_I: {
                            if ((isCTRL || isCOMMAND) && isSHIFT) {
                                if (debug) {
                                    openDebug(true);
                                }
                                return true;
                            }
                            break;
                        }
                    }
                }
                return false;
            }
        });

        client_.addLifeSpanHandler(new CefLifeSpanHandlerAdapter() {
            @Override
            public void onAfterCreated(CefBrowser browser) {
                if (url != "") {
                    browser.loadURL(url);
                    url = "";
                }
            }
        });

        client_.addLoadHandler(new CefLoadHandlerAdapter() {
            @Override
            public void onLoadStart(CefBrowser browser, CefFrame frame, TransitionType transitionType) {
                browser.executeJavaScript(helpers, "localhost", 1);
            }

            @Override
            public void onLoadEnd(CefBrowser browser, CefFrame frame, int httpStatusCode) {
                ExecuteCallBack("loaded", -1);
            }
        });

        try {
            helpers = new String(Files.readAllBytes(Paths.get(ScilabConstants.SCI.getCanonicalPath(), "/modules/gui/etc/ScilabBrowser.js")));
        } catch (IOException e) {
            e.printStackTrace();
        }
    }

    @Override
    public void addToolBar(ToolBar toolBarToAdd) {
        throw new UnsupportedOperationException("Unimplemented method 'addToolBar'");
    }

    @Override
    public void addMenuBar(MenuBar menuBarToAdd) {
        throw new UnsupportedOperationException("Unimplemented method 'addMenuBar'");
    }

    @Override
    public void addInfoBar(TextBox infoBarToAdd) {
        throw new UnsupportedOperationException("Unimplemented method 'addInfoBar'");
    }

    @Override
    public Size getDims() {
        return new Size(super.getSize().width, super.getSize().height);
    }

    @Override
    public void setDims(Size newSize) {

        setSize(newSize.getWidth(), newSize.getHeight());

        if (browser_ != null)
        {
            Dimension s = browser_.getUIComponent().getSize();
            //System.out.printf("Size: %f %f\n", s.getWidth(), s.getHeight());
            //browser_.getUIComponent().setSize(newSize.getWidth(), newSize.getHeight());
            //browser_.getUIComponent().setPreferredSize(new Dimension(newSize.getWidth(), newSize.getHeight()));
        }
    }

    @Override
    public Position getPosition() {
        return PositionConverter.javaToScilab(getLocation(), getSize(), getParent());
    }

    @Override
    public void setPosition(Position newPosition) {
        Position javaPosition = PositionConverter.scilabToJava(newPosition, getDims(), getParent());
        setLocation(javaPosition.getX(), javaPosition.getY());
        //browser_.getUIComponent().setLocation(0, 0);
    }

    @Override
    public void draw() {
        throw new UnsupportedOperationException("Unimplemented method 'draw'");
    }

    @Override
    public MenuBar getMenuBar() {
        throw new UnsupportedOperationException("Unimplemented method 'getMenuBar'");
    }

    @Override
    public ToolBar getToolBar() {
        throw new UnsupportedOperationException("Unimplemented method 'getToolBar'");
    }

    @Override
    public TextBox getInfoBar() {
        throw new UnsupportedOperationException("Unimplemented method 'getInfoBar'");
    }

    @Override
    public void resetBackground() {
        throw new UnsupportedOperationException("Unimplemented method 'resetBackground'");
    }

    @Override
    public void resetForeground() {
        throw new UnsupportedOperationException("Unimplemented method 'resetForeground'");
    }

    @Override
    public void setText(String text) {
        throw new UnsupportedOperationException("Unimplemented method 'setText'");
    }

    @Override
    public void setEmptyText() {
        throw new UnsupportedOperationException("Unimplemented method 'setEmptyText'");
    }

    @Override
    public String getText() {
        throw new UnsupportedOperationException("Unimplemented method 'getText'");
    }

    @Override
    public void setCallback(CommonCallBack callback) {
    }

    @Override
    public void setHorizontalAlignment(String alignment) {
        throw new UnsupportedOperationException("Unimplemented method 'setHorizontalAlignment'");
    }

    @Override
    public void setVerticalAlignment(String alignment) {
        throw new UnsupportedOperationException("Unimplemented method 'setVerticalAlignment'");
    }

    @Override
    public void setRelief(String reliefType) {
        throw new UnsupportedOperationException("Unimplemented method 'setRelief'");
    }

    @Override
    public void destroy() {
        throw new UnsupportedOperationException("Unimplemented method 'destroy'");
    }

    @Override
    public void setId(Integer id) {
        uid = id;
    }

    @Override
    public Integer getId() {
        return uid;
    }

    @Override
    public void update(int property, Object value) {

        switch (property) {
            case __GO_UI_URL__:
                url = ((String) value);
                browser_.loadURL(url);
                break;
            case __GO_UI_DATA__:
                String data = (String)value;
                if (data.equals("")) return; //ignore empty data (used to clean previous value)

                data = data.replace("\"", "\\\"");
                String code = String.format("fromScilabInternal(\"%s\")", data);
                browser_.executeJavaScript(code, "localhost", 1);
                break;
            case __GO_CALLBACK__:
                callback = (String)value;
                break;
            case __GO_CALLBACKTYPE__:
                callbackType = (Integer)value;
                break;
            case __GO_UI_DEBUG__:
                debug = (Boolean)value;
                break;
            default : {
                SwingViewWidget.update(this, property, value);
                break;
            }
        }
    }

    public void dispose() {
        if (devToolsDialog != null) {
            browser_.getDevTools().close(true);
            devToolsDialog.dispose();
            devToolsDialog = null;
        }

        if (browser_ != null) {
            browser_.close(true);
        }

        ScilabBrowser.release(client_);
    }

    public void openDebug(boolean toggle) {
        if (devToolsDialog == null) {
            devToolsDialog = new JFrame();
            devToolsDialog.setDefaultCloseOperation(WindowConstants.HIDE_ON_CLOSE);
            devToolsDialog.setSize(800, 600);
            devToolsDialog.add(browser_.getDevTools().getUIComponent());
        }

        if (toggle)
        {
            devToolsDialog.setVisible(!devToolsDialog.isVisible());
        }
        else
        {
            devToolsDialog.setVisible(true);
        }
    }

    private int ExecuteCallBack(String msg, long queryId) {
        if (callback != "") {
            String data = msg.replace("\"", "\"\"");
            String str = "if exists(\"gcbo\") then %oldgcbo = gcbo; end;"
                    + "gcbo = getcallbackobject(" + uid + ");"
                    + "%cb = #(data) -> (u = gcbo;u.data = toJSON(struct(\"scilabcallbackID\", " + queryId + ", \"data\", data));u.data = \"\";);"
                    + callback + "(fromJSON(\"" + data + "\"), %cb);"
                    + "if exists(\"%oldgcbo\") then gcbo = %oldgcbo; else clear gcbo; end;"
                    + "clear %cb;";

            switch (callbackType) {
                case CallBack.SCILAB_INSTRUCTION:
                case CallBack.SCILAB_FUNCTION:
                    return InterpreterManagement.putCommandInScilabQueue(str);
                case CallBack.SCILAB_NOT_INTERRUPTIBLE_INSTRUCTION:
                case CallBack.SCILAB_NOT_INTERRUPTIBLE_FUNCTION:
                    return InterpreterManagement.requestScilabExec(str);
            }
        }
        return 0;
    }
}
