/*
 * Scilab ( https://www.scilab.org/ ) - This file is part of Scilab
 * Copyright (C) 2007-2008 - INRIA - Vincent COUVERT
 *
 * Copyright (C) 2012 - 2016 - Scilab Enterprises
 * Copyright (C) 2020 - UTC - Stéphane MOTTELET
 *
 * This file is hereby licensed under the terms of the GNU GPL v2.0,
 * pursuant to article 5.3.4 of the CeCILL v.2.1.
 * This file was originally licensed under the terms of the CeCILL v2.1,
 * and continues to be available under such terms.
 * For more information, see the COPYING file which you should have received
 * along with this program.
 *
 */

package org.scilab.modules.console;

import java.awt.Dimension;
import java.awt.Container;
import java.awt.dnd.DnDConstants;
import java.awt.dnd.DropTarget;
import java.awt.event.FocusAdapter;
import java.awt.event.MouseWheelListener;
import java.awt.event.FocusEvent;
import java.awt.event.MouseWheelEvent;
import java.io.Writer;
import java.util.ArrayList;
import java.util.List;
import java.util.LinkedList;
import java.util.concurrent.BlockingQueue;

import javax.swing.BorderFactory;
import javax.swing.JPanel;
import javax.swing.JFrame;
import javax.swing.text.StyledDocument;
import javax.swing.text.Element;
import javax.swing.text.View;
import javax.swing.text.StyleContext;
import javax.swing.text.PlainView;
import javax.swing.WindowConstants;
import javax.swing.JTextPane;

/*
import javax.swing.SwingUtilities;
import javax.swing.text.BadLocationException;
import javax.swing.text.ElementIterator;
import javax.swing.text.JTextComponent;
import javax.swing.text.StyleConstants;
import javax.swing.text.StyledDocument;
import javax.swing.text.html.HTML;
import javax.swing.text.html.HTMLDocument;
import javax.swing.text.html.HTMLEditorKit;
*/

import javax.swing.text.ViewFactory;

import org.scilab.modules.commons.ScilabConstants;

import com.artenum.rosetta.interfaces.ui.OutputView;
import com.artenum.rosetta.util.BufferedWriter;

import java.awt.BorderLayout;

import org.cef.CefApp;
import org.cef.CefClient;
import org.cef.CefSettings;
import org.cef.browser.CefBrowser;
import org.cef.browser.CefFrame;
import org.cef.browser.CefMessageRouter;
import org.cef.browser.CefMessageRouter.CefMessageRouterConfig;
import org.cef.handler.CefMessageRouterHandlerAdapter;
import org.cef.handler.CefContextMenuHandlerAdapter;
import org.cef.callback.CefQueryCallback;
import org.cef.callback.CefContextMenuParams;
import org.cef.callback.CefMenuModel;


/**
 * Scilab Console UI which contains the previous commands and their outputs
 *
 * @author Vincent COUVERT
 */
@SuppressWarnings(value = { "serial" })
public class SciOutputView extends JPanel implements OutputView, ViewFactory {
    private static final long serialVersionUID = 1L;

    private static final int BUFFER_SIZE = 10;

    private Boolean ready = false;

    private String activeStyle;

    private String lastAppendedStyle;

    private List<String> queue = new ArrayList<String>();

    private BlockingQueue<StringBuffer> bufferQueue;

    private LinkedList<String> styleQueue;

    private StringBuffer currentWorkingBuffer;

    private SciConsole console;

    private Thread thread;

    private int insertPosition;

    private int maxNumberOfLines;

    private boolean lastEOL;

// JCEF
    private static CefApp cefApp_;
    private CefClient client_;
    private CefBrowser browser_;
    private JFrame devToolsDialog;


    /**
     * Constructor
     */
    public SciOutputView() {
        super();

        System.out.println("SciOutputView cstor");
        boolean useOSR = false;
        if (cefApp_ == null) {
            CefSettings settings = new CefSettings();
            settings.windowless_rendering_enabled = useOSR;
            settings.log_severity = CefSettings.LogSeverity.LOGSEVERITY_DISABLE;
            cefApp_ = CefApp.getInstance(settings);
        }

        client_ = cefApp_.createClient();
        String url = "file://" + ScilabConstants.SCI.getPath() + "/modules/console/src/web/console.html";
        System.out.println("url: " + url);
        browser_ = client_.createBrowser(url, useOSR, false);

        client_.addContextMenuHandler(new CefContextMenuHandlerAdapter() {
            @Override
            public void onBeforeContextMenu(CefBrowser browser_, CefFrame frame, CefContextMenuParams params, CefMenuModel model){
                model.clear();
            }
        });

        // add listener from javascript
        client_.addMessageRouter(CefMessageRouter.create(new CefMessageRouterConfig("Scilab", "ScilabAbort"), new CefMessageRouterHandlerAdapter() {
            @Override
            public boolean onQuery(CefBrowser browser_, CefFrame frame, long queryId, String request, boolean persistent, CefQueryCallback callback) {
                String[] req = request.split(":", -1);
                System.out.println("onQuery: " + req[0]);
                switch(req[0]) {
                    case "ready":
                        ready = true;
                        /*
                        ((SwingScilabDockablePanel)((SwingScilabConsole)getConsole()).getParent()).getParentWindow().addWindowListener(new WindowAdapter() {
                            public void windowClosing(WindowEvent e) {
                                close();
                            }
                        });
                        */
                        sendQueue();
                        return true;
                    case "devtools":
                        openDevTools();
                        return true;
                    case "size":
                        int w = Integer.parseInt(req[1]);
                        int h = Integer.parseInt(req[2]);
                        System.out.println("Size: " + w + " " + h);
                        setPreferredSize(new Dimension(w, h));
                        return true;
                    default:
                        return false;
                }
            }
        }));

        setMaxSize(10000);
        setBorder(BorderFactory.createEmptyBorder(0, 0, 0, 0));
        setPreferredSize(new Dimension(100, 10));
        // Enabled Drag&Drop with this component
        //this.setDragEnabled(true);
        //this.setDoubleBuffered(true);

        setLayout(new BorderLayout());
        //setHasLayout(true);
        add(BorderLayout.CENTER, browser_.getUIComponent());

        //openDevTools();
    }

    public void close() {
        if (devToolsDialog != null) {
            browser_.getDevTools().close(true);
            devToolsDialog.dispose();
            devToolsDialog = null;
        }

        client_.dispose();
    }

    private void sendQueue() {
        for (int i = 0; i < queue.size(); ++i) {
            displayLineBufferHtml(queue.get(i), "");
        }
    }

    private void clearContent() {
    }

    /**
     * Unselect text if selected one exists
     */
    public void removeSelection() {
    }

    /**
     * @param styledDocument
     */
    public void setStyledDocument(StyledDocument styledDocument) {
    }

    public void resetLastEOL() {
        lastEOL = false;
    }

    /**
     * Display a buffer entry in the console using HTML
     *
     * @param buff  the string to write
     * @param style the style to use to format the string
     */
    private void displayLineBufferHtml(String buff, String style) {
        System.out.println("!" + buff + "!");
        if (ready == false) {
            queue.add(buff);
            return;
        }

        // replace all CR+LF occurences by a LF
        buff = buff.replaceAll("\r\n","\n");

        System.out.printf("<%s>\n", buff);
        boolean bWithCR = buff.contains("\r");
        if (bWithCR) {
            System.out.println("CR");
        }

        if (lastEOL == false && buff.equals("\n")) {
            System.out.println("LF1");
            lastEOL = true;
            return;
        }

        String[] lines = buff.split("\n");
        for (int i = 0; i < lines.length; ++i) {
            if (lastEOL == false) {
                System.out.printf("NOCR [%s]", lines[i]);
                String code = String.format("fromJava({data: \"%s\"});", lines[i]);
                browser_.executeJavaScript(code, "localhost", 1);
            } else {
                System.out.printf("[%s]\n", lines[i]);
                String code = String.format("fromJava({data: \"%s\"});", lines[i]);
                browser_.executeJavaScript(code, "localhost", 1);
            }

            lastEOL = true;
        }

        lastEOL = buff.endsWith("\n");
        if (lines.length == 0 && lastEOL) {
            System.out.println("LF2");
            String code = String.format("fromJava({data: \"\"});");
            browser_.executeJavaScript(code, "localhost", 1);
            lastEOL = false;
        }
        /*
        if (buff.isEmpty()) {
            return;
        }

        boolean slastEOL = lastEOL;
        lastEOL = buff.equals("\n");
        if (slastEOL == false && lastEOL) {
            System.out.println("LF1");
            lastEOL = true;
            return;
        }

        String[] lines = buff.split("\n");
        for (int i = 0; i < lines.length; ++i) {
            try {
                if (i == 0 && lastEOL == false) {
                    System.out.printf("NOCR [%s]", lines[i]);
                    ((HTMLDocument) getDocument()).insertBeforeEnd(body, "<pre>" + "NOCR " + lines[i] + "</pre>" );
                } else {
                    System.out.printf("[%s]", lines[i]);
                    ((HTMLDocument) getDocument()).insertBeforeEnd(body, "<pre>" + lines[i] + "</pre>" );
                }
            } catch (BadLocationException e1) {
                // TODO Auto-generated catch block
                e1.printStackTrace();
            } catch (IOException e1) {
                // TODO Auto-generated catch block
                e1.printStackTrace();
            }
        }

        if (lines.length == 0 && lastEOL) {
            System.out.println("[]LF2");
            try {
                ((HTMLDocument) getDocument()).insertBeforeEnd(body, "<pre></pre>" );
                lastEOL = false;
            } catch (BadLocationException e1) {
                // TODO Auto-generated catch block
                e1.printStackTrace();
            } catch (IOException e1) {
                // TODO Auto-generated catch block
                e1.printStackTrace();
            }
        }
        */
        /*
        // DEBUG: display HTML contents in console
        StringWriter writer = new StringWriter();
        try {
            getEditorKit().write(writer, ((HTMLDocument) getDocument()), 0, ((HTMLDocument) getDocument()).getLength());
        } catch (IOException e1) {
            // TODO Auto-generated catch block
            e1.printStackTrace();
        } catch (BadLocationException e1) {
            // TODO Auto-generated catch block
            e1.printStackTrace();
        }
        System.out.println(writer.toString());
        */
    }

    /**
     * Adds text to the output view and change the size of others components if
     * necessary
     *
     * @param content text to add
     */
    public void append(String content) {
        // append(content, activeStyle);
        displayLineBufferHtml(content, activeStyle);
    }

    /**
     * Adds text to the output view and change the size of others components if
     * necessary
     *
     * @param content   text to add
     * @param styleName style to set for content
     */
    public void append(String content, String styleName) {
        /*if (styleName.equals(lastAppendedStyle) && bufferQueue.size() > 1) {
            currentWorkingBuffer.append(content);
        } else {
            lastAppendedStyle = styleName;
            styleQueue.add(lastAppendedStyle);
            try {
                currentWorkingBuffer = new StringBuffer(content);
                bufferQueue.put(currentWorkingBuffer);
            } catch (InterruptedException e) {
                e.printStackTrace();
            }
        }
        if (!thread.isAlive()) {
            thread.run();
        }*/
    }

    /**
     * Gets the error writer
     *
     * @return the error writer
     * @see com.artenum.rosetta.interfaces.ui.OutputView#getErrorWriter()
     */
    public Writer getErrorWriter() {
        return new BufferedWriter(StyleContext.DEFAULT_STYLE, bufferQueue, styleQueue);
    }

    /**
     * Gets the writer
     *
     * @return the writer
     * @see com.artenum.rosetta.interfaces.ui.OutputView#getWriter()
     */
    public Writer getWriter() {
        return new BufferedWriter(StyleContext.DEFAULT_STYLE, bufferQueue, styleQueue);
    }

    /**
     * Resets the output view (remove text)
     *
     * @see com.artenum.rosetta.interfaces.ui.OutputView#reset()
     */
    public void reset() {
        /*setText("");
        setCaretPosition(0);
        lastEOL = false;*/
    }

    /**
     * Move the caret to the beginning of the styled document
     *
     * @see com.artenum.rosetta.interfaces.ui.OutputView#setCaretPositionToBeginning()
     */
    public void setCaretPositionToBeginning() {
        insertPosition = 0;
        //setCaretPosition(0);
    }

    /**
     * Move the caret to the end of the styled document
     *
     * @see com.artenum.rosetta.interfaces.ui.OutputView#setCaretPositionToEnd()
     */
    public void setCaretPositionToEnd() {
        insertPosition = 0;
        //setCaretPosition(getDocument().getLength());
    }

    /**
     * Set the style for current text
     *
     * @param styleName the style to set
     * @see com.artenum.rosetta.interfaces.ui.OutputView#setStyleName(java.lang.String)
     */
    public void setStyleName(String styleName) {
        activeStyle = styleName;
    }

    /**
     * Sets the console object containing this output view
     *
     * @param c the console associated
     */
    public void setConsole(SciConsole c) {
        console = c;

        // Drag n' Drop handling
        this.setDropTarget(new DropTarget(this, DnDConstants.ACTION_COPY_OR_MOVE, new SciDropTargetListener(console)));

        // Commented because now done by the caret class
        // FocusMouseListener focusGrabber = new FocusMouseListener(console);
        // this.addMouseListener(focusGrabber);
    }

    /**
     * Gets the console object containing this output view
     *
     * @return the console associated
     */
    public SciConsole getConsole() {
        return console;
    }

    /**
     * Get the current thread used to display
     *
     * @return the thread
     */
    public Thread getThread() {
        return thread;
    }

    /**
     * Set the maximum number of lines to keep before deleting the older one
     *
     * @param number the maximum
     */
    public void setMaxSize(int number) {
        maxNumberOfLines = Math.max(1, number);
    }

    public View create(Element e) {
        System.out.println("SciOutputView::create");
        return new PlainView(e) {
            public Container getContainer() {
                return SciOutputView.this;
            }
        };
    }

    public void setText(String text) {

    }

    public String getText() {
        return "";
    }

    public void setEditable(boolean edit) {

    }

    public String getSelectedText() {
        return null;
    }

    public void setSelection(int start, int end) {

    }

    public void openDevTools() {
        if (devToolsDialog == null) {
            System.out.println("create devtools");
            devToolsDialog = new JFrame();
            devToolsDialog.setDefaultCloseOperation(WindowConstants.HIDE_ON_CLOSE);
            devToolsDialog.setSize(800, 600);
            devToolsDialog.add(browser_.getDevTools().getUIComponent());
            devToolsDialog.setVisible(true);
        } else {
            //just toogle visibility
            devToolsDialog.setVisible(!devToolsDialog.isVisible());
            System.out.println("show/hide devtools");
        }
    }
}
