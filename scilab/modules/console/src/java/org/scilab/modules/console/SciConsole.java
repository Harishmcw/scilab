/*
 * Scilab ( https://www.scilab.org/ ) - This file is part of Scilab
 * Copyright (C) 2007-2008 - INRIA - Vincent COUVERT
 *
 * Copyright (C) 2012 - 2016 - Scilab Enterprises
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

import java.awt.AWTException;
import java.awt.BorderLayout;
import java.awt.Color;
import java.awt.Dimension;
import java.awt.Font;
import java.awt.Graphics;
import java.awt.KeyboardFocusManager;
import java.awt.MouseInfo;
import java.awt.Point;
import java.awt.Rectangle;
import java.awt.Robot;
import java.awt.Toolkit;
import java.awt.datatransfer.StringSelection;
import java.awt.event.FocusEvent;
import java.awt.event.FocusListener;
import java.awt.event.InputEvent;
import java.awt.event.KeyEvent;
import java.awt.event.KeyListener;
import java.awt.image.BufferedImage;
import java.io.File;
import java.util.ArrayList;
import java.util.Arrays;
import java.util.List;
import java.util.Map;
import java.util.Vector;
import java.util.concurrent.BlockingQueue;
import java.util.concurrent.LinkedBlockingQueue;
import java.util.concurrent.Semaphore;

import javax.swing.BorderFactory;
import javax.swing.JFrame;
import javax.swing.JPanel;
import javax.swing.KeyStroke;
import javax.swing.SwingUtilities;
import javax.swing.WindowConstants;

import org.cef.CefApp;
import org.cef.CefClient;
import org.cef.CefSettings;
import org.cef.browser.CefBrowser;
import org.cef.browser.CefFrame;
import org.cef.browser.CefMessageRouter;
import org.cef.browser.CefMessageRouter.CefMessageRouterConfig;
import org.cef.callback.CefContextMenuParams;
import org.cef.callback.CefDragData;
import org.cef.callback.CefMenuModel;
import org.cef.callback.CefQueryCallback;
import org.cef.handler.CefContextMenuHandlerAdapter;
import org.cef.handler.CefDragHandler;
import org.cef.handler.CefKeyboardHandlerAdapter;
import org.cef.handler.CefMessageRouterHandlerAdapter;
import org.cef.misc.EventFlags;
import org.scilab.modules.action_binding.InterpreterManagement;
import org.scilab.modules.commons.OS;
import org.scilab.modules.commons.ScilabConstants;
import org.scilab.modules.commons.xml.ScilabXMLUtilities;
import org.scilab.modules.commons.xml.XConfiguration;
import org.scilab.modules.completion.Completion;
import org.scilab.modules.history_manager.HistoryManagement;
import org.scilab.modules.localization.Messages;

/**
 * Main class for Scilab Console based on Generic Console from Artenum
 * @author Vincent COUVERT
 */
public abstract class SciConsole extends JPanel {

    private class FakeBrowser extends JPanel {

        private BufferedImage image;

        public FakeBrowser() {
            setBackground(Color.WHITE);
        }

        public void setImage(BufferedImage image) {
            this.image = image;
        }
        @Override
        protected void paintComponent(Graphics g) {
            super.paintComponent(g);
            g.drawImage(image, 0, 0, null);
        }
    };

    private static final long serialVersionUID = 1L;

    private static final int LINE_NUMBER_IN_PROMPT = 2;

    private static final String CRLF = "\r\n";
    private static final String CR = "\r";
    private static final String LF = "\n";

    private static final String XPATH_CONSOLE_KEY = "//general/shortcuts/body/actions/action-folder[@name='Console']/action";
    private static final String XPATH_CONSOLE_ACTION = "/map/console/entry";

    /**
     * Maximum length of a command send to Scilab
     */
    private static final int MAX_CMD_LENGTH = 4096;

    private static Map<KeyStroke, String> actionKeys;
    private static final Map<String, String> actionToName;

    static {
        org.w3c.dom.Document doc = ScilabXMLUtilities.readDocument(System.getenv("SCI") + "/modules/console/etc/Actions-Configuration.xml");
        actionToName = XConfiguration.get(doc, "name", String.class, "action", String.class, XPATH_CONSOLE_ACTION);
    }

    /**
     * Value used to get one char from user input (when using [more y or n ?])
     */
    private int userInputValue;

    /**
     * Protection for userInputValue variable R/W
     */
    private Semaphore canReadUserInputValue = new Semaphore(1);

    /**
     * Boolean flag used to store the state of Scilab (true is all works done)
     */
    private boolean workDone;

    private boolean atBottom;

    private boolean isToHome;

    private Object searchField;

    private int maxNumberOfLines;

    private static List<String> waitingQueue = new ArrayList<String>();
    private static BlockingQueue<String> queue = new LinkedBlockingQueue<String>();
    private static BlockingQueue<Boolean> displayQueue = new LinkedBlockingQueue<Boolean>();
    private boolean lastEOL;

    // JCEF
    private static CefApp cefApp_;
    private CefClient client_;
    private CefBrowser browser_;
    private JFrame devToolsDialog;
    public boolean ready;

    private FakeBrowser fakeBrowser = new FakeBrowser();

    //Input
    private boolean disableLock = false;
    private Thread concurrentThread = null;
    private String defaultPrompt;

    private String selectedText;

    private Color background = null;
    private Color foreground = null;

    private int linesRow = 0;
    private int linesCol = 80;
    //DnD
    private List<String> dragFiles = new ArrayList<String>();

    /**
     * Constructor
     */
    public SciConsole() {
        super(new BorderLayout());

        ready = false;
        boolean useOSR = false;
        if (cefApp_ == null) {
            CefSettings settings = new CefSettings();
            settings.windowless_rendering_enabled = useOSR;
            settings.log_severity = CefSettings.LogSeverity.LOGSEVERITY_DISABLE;
            List<String> cefArgs = new ArrayList<>();
            if (OS.get() == OS.MAC) {
                // Development version: JCEF is in SCI/lib/thirdparty/jcef/
                // Packaged version:  JCEF is in SCI/../../lib/thirdparty/jcef/
                String pathPrefix = ""; // Development version
                if (new File(ScilabConstants.SCI.getPath() + "/lib/thirdparty/jcef/Chromium Embedded Framework.framework").exists() == false) {
                    pathPrefix = "/../.."; // Packaged version
                }
                cefArgs.add(0, "--framework-dir-path=" + ScilabConstants.SCI.getPath() + pathPrefix + "/lib/thirdparty/jcef/Chromium Embedded Framework.framework");
                cefArgs.add(0, "--main-bundle-path=" + ScilabConstants.SCI.getPath() + pathPrefix + "/lib/thirdparty/jcef/jcef Helper.app");
                cefArgs.add(0, "--browser-subprocess-path=" + ScilabConstants.SCI.getPath() + pathPrefix + "/lib/thirdparty/jcef/jcef Helper.app/Contents/MacOS/jcef Helper");
                // The following settings are mandatory for packaged version
                settings.resources_dir_path = ScilabConstants.SCI.getPath() + pathPrefix + "/lib/thirdparty/jcef/Chromium Embedded Framework.framework/Resources/";
                settings.locales_dir_path = ScilabConstants.SCI.getPath() + pathPrefix + "/lib/thirdparty/jcef/Chromium Embedded Framework.framework/Resources/";
                settings.browser_subprocess_path = ScilabConstants.SCI.getPath() + pathPrefix + "/lib/thirdparty/jcef/jcef Helper.app";
            }
            CefApp.startup(cefArgs.toArray(new String[0]));
            cefApp_ = CefApp.getInstance(cefArgs.toArray(new String[0]), settings);
        }

        client_ = cefApp_.createClient();
        String url = "file://" + ScilabConstants.SCI.getPath() + "/modules/console/src/web/console.html";
        browser_ = client_.createBrowser(url, useOSR, false);

        client_.addContextMenuHandler(new CefContextMenuHandlerAdapter() {
            @Override
            public void onBeforeContextMenu(CefBrowser browser_, CefFrame frame, CefContextMenuParams params, CefMenuModel model){
                model.clear();
            }
        });

        addFocusListener(new FocusListener() {
            public void focusGained(FocusEvent e) {
                browser_.setFocus(true);
                sendToHTML("focus");
            }

            public void focusLost(FocusEvent e) {
                browser_.setFocus(false);
                getComponentPopupMenu().setVisible(false);
            }
        });

        client_.addDragHandler(new CefDragHandler() {

            @Override
            public boolean onDragEnter(CefBrowser browser, CefDragData data, int mask) {
                if (data.isFile()) {
                    Vector<String> names = new Vector<String>();
                    if (data.getFileNames(names)) {
                        dragFiles = new ArrayList<String>(names);
                    }
                }
                return false;
            }
        });

        client_.addKeyboardHandler(new CefKeyboardHandlerAdapter() {
            @Override
            public boolean onKeyEvent(CefBrowser browser, CefKeyEvent event) {
                boolean isMac = OS.get() == OS.MAC;
                boolean isCTRL = isMac == false && event.modifiers == EventFlags.EVENTFLAG_CONTROL_DOWN;
                boolean isCOMMAND = isMac && event.modifiers == EventFlags.EVENTFLAG_COMMAND_DOWN;

                if (event.type == CefKeyEvent.EventType.KEYEVENT_RAWKEYDOWN && (isCTRL || isCOMMAND))
                {
                    switch (event.windows_key_code) {
                        case KeyEvent.VK_E:
                        case KeyEvent.VK_O:
                        case KeyEvent.VK_L:
                        case KeyEvent.VK_S:
                        case KeyEvent.VK_P:
                        case KeyEvent.VK_Q: {
                            KeyEvent ke = new KeyEvent(getMe(), KeyEvent.KEY_PRESSED, System.currentTimeMillis(), isMac ? InputEvent.META_DOWN_MASK : InputEvent.CTRL_DOWN_MASK , event.windows_key_code, (char)event.windows_key_code);
                            KeyboardFocusManager.getCurrentKeyboardFocusManager().dispatchKeyEvent(ke);
                            return true;
                        }
                        default: {
                            return false;
                        }
                    }
                }

                return false;
            }
        });

        // add listener from javascript
        client_.addMessageRouter(CefMessageRouter.create(new CefMessageRouterConfig("Scilab", "ScilabAbort"), new CefMessageRouterHandlerAdapter() {
            @Override
            public boolean onQuery(CefBrowser browser_, CefFrame frame, long queryId, String request, boolean persistent, CefQueryCallback callback) {
                String[] req = request.split("::", -1);
                //System.out.printf("onQuery: %s\n",req[0]);
                switch(req[0]) {
                    case "ready": {
                        ready = true;
                        //openDevTools();
                        updateKeys();
                        background = Color.getColor(req[1]);
                        foreground = Color.getColor(req[1]);
                        sendQueue();
                        return true;
                    }
                    case "contextmenu":
                        requestFocus();
                        getComponentPopupMenu().setLocation(MouseInfo.getPointerInfo().getLocation());
                        getComponentPopupMenu().setVisible(true);
                        return true;
                    case "reload":
                        browser_.reloadIgnoreCache();
                        return true;
                    case "focus":
                        requestFocus();
                        return true;
                    case "copy":
                        Toolkit.getDefaultToolkit().getSystemClipboard().setContents(new StringSelection(req[1]), null);
                        return true;
                    case "paste":
                        pasteAction();
                        return true;
                    case "devtools":
                        openDevTools();
                        return true;
                    case "size":
                        //System.out.println("size: " + request);
                        int w = Integer.parseInt(req[1]);
                        int h = Integer.parseInt(req[2]);
                        setPreferredSize(new Dimension(w, h));
                        linesCol = Integer.parseInt(req[3]);
                        linesRow = Integer.parseInt(req[4]);
                        scilabLinesUpdate();
                        return true;
                    case "input": {
                        String command = null;
                        if (req.length > 2) {
                            command = String.join("::", Arrays.copyOfRange(req, 1, req.length));
                        } else {
                            command = req[1];
                        }

                        sendCommandsToScilab(command, true, true);
                        return true;
                    }
                    case "previous": {
                        String res = historyPrevious(req[1], Boolean.parseBoolean(req[2]));
                        callback.success(res);
                        return true;
                    }
                    case "next": {
                        String res = historyNext(req[1], Boolean.parseBoolean(req[2]));
                        callback.success(res);
                        return true;
                    }
                    case "completion": {
                        String res = completion(req[1], Integer.parseInt(req[2]));
                        callback.success(res);
                        return true;
                    }
                    case "completeline" : {
                        boolean isFile = req[3].equals(Messages.gettext("File")) || req[3].equals(Messages.gettext("Directory"));
                        String newLine = Completion.completelineforjava(req[1], req[2], isFile, req[4]);
                        callback.success(newLine);
                        return true;
                    }
                    case "file": {
                        for (int i = 0; i < dragFiles.size(); ++i) {
                            if (dragFiles.get(i).endsWith(req[1])) {
                                InterpreterManagement.putCommandInScilabQueue(String.format("exec(\"%s\");", dragFiles.get(i)));
                            }
                        }
                        return true;
                    }
                    case "interrupt": {
                        InterpreterManagement.requestScilabExec("pause;");
                        return true;
                    }
                    case "interruptcommand": {
                        InterpreterManagement.interruptScilab();

                        String command = null;
                        if (req.length > 2) {
                            command = String.join("::", Arrays.copyOfRange(req, 1, req.length));
                        } else {
                            command = req[1];
                        }

                        append(defaultPrompt + command + LF);
                        sendCommandsToScilab("", false, false);
                        return true;
                    }
                    case "select": {
                        selectedText = req[1];
                        return true;
                    }
                    case "clear": {
                        clear();
                        return true;
                    }
                    case "cleared": {
                        lockOutput--;
                        if (lockOutput == 0) {
                            for (String s : outputList) {
                                append(s);
                            }
                            outputList.clear();
                        }
                        return true;
                    }
                    case "help": {
                        System.out.printf("help: %s\n", req[1]);
                        selectedText = req[1];
                        helpOnTheKeyword();
                        return false;
                    }
                    case "version": {
                        String version = String.format("chrome: %s\njcef  : %s\ncef   : %s", cefApp_.getVersion().getChromeVersion(), cefApp_.getVersion().getJcefVersion(), cefApp_.getVersion().getCefVersion());
                        callback.success(version);
                        return true;
                    }
                    default:
                        System.out.println("not managed: " + request);
                        return false;
                }
            }
        }));

        setMaxSize(10000);
        setBorder(BorderFactory.createEmptyBorder(0, 0, 0, 0));
        setPreferredSize(new Dimension(100, 10));
        add(browser_.getUIComponent(), BorderLayout.CENTER);

        XConfiguration.addXConfigurationListener(new org.scilab.modules.console.ConsoleConfiguration(this));

        setForeground(ConsoleOptions.getConsoleColor().foreground);
        setBackground(ConsoleOptions.getConsoleColor().background);
        setFont(ConsoleOptions.getConsoleFont().font);
        setCaretColor(ConsoleOptions.getConsoleColor().cursor);
    }

    public SciConsole getMe() {
        return this;
    }

    public void configurationChanged(org.scilab.modules.console.ConsoleConfiguration.Conf conf) {
        if (conf.color) {
            System.out.println("configurationChanged color");
            setForeground(ConsoleOptions.getConsoleColor().foreground);
            setBackground(ConsoleOptions.getConsoleColor().background);
            setCaretColor(ConsoleOptions.getConsoleColor().cursor);
        }
        if (conf.font) {
            System.out.println("configurationChanged font");
            setFont(ConsoleOptions.getConsoleFont().font);
        }

        if (conf.display) {
            System.out.println("configurationChanged lines");
            setMaxSize(ConsoleOptions.getConsoleDisplay().maxOutputLines);
            scilabLinesUpdate();
        }

        if (conf.keymap) {
            System.out.println("configurationChanged keymap");
            updateKeys();
        }
    }

    public void updateKeys() {

        //clear all shorctuts
        sendToHTML("clear-shortcut");
        for (Map.Entry<KeyStroke, String> entry : getActionKeys().entrySet()) {
            System.out.println(entry.getKey().getModifiers() + "+" + entry.getKey().getKeyCode() + ":" + entry.getValue());

            int charCode = entry.getKey().getKeyCode();
            boolean isCTRL = (entry.getKey().getModifiers() & InputEvent.CTRL_DOWN_MASK) == InputEvent.CTRL_DOWN_MASK;
            isCTRL |= (entry.getKey().getModifiers() & InputEvent.META_DOWN_MASK) == InputEvent.META_DOWN_MASK;

            boolean isALT  = (entry.getKey().getModifiers() & InputEvent.ALT_DOWN_MASK) == InputEvent.ALT_DOWN_MASK;
            String action = entry.getValue();

            sendToHTML("shortcut", action, charCode, isCTRL, isALT);
        }
    }

    public static Map<KeyStroke, String> getActionKeys() {
        if (actionKeys == null) {
            org.w3c.dom.Document doc = XConfiguration.getXConfigurationDocument();
            actionKeys = XConfiguration.get(doc, "key", KeyStroke.class, "name", String.class, XPATH_CONSOLE_KEY);
        }

        return actionKeys;
    }

    public static Map<String, String> getActionName() {
        return actionToName;
    }

    /**
     * Set the shortcuts in the pane relatively to the file
     * keysConfiguration.xml
     *
     * @param sep
     *            the textpane
     * @param ed
     *            the SciNotes editor
     */
    /**
     * Updates Scilab internal variables containing the size of the console
     * These variables are used to format data before displaying it
     */
    public void scilabLinesUpdate() {
        if (ConsoleOptions.getConsoleDisplay().adaptToDisplay) {
            GuiManagement.setScilabLines(Math.max(1, linesRow), linesCol);
        } else {
            GuiManagement.forceScilabLines(ConsoleOptions.getConsoleDisplay().nbLines, ConsoleOptions.getConsoleDisplay().nbColumns);
        }
        /*
        if (ConsoleOptions.getConsoleDisplay().adaptToDisplay) {
            // Size of the console
            int outputViewWidth = jSP.getViewport().getExtentSize().width;

            // Size of a char
            OutputView outputView = this.getConfiguration().getOutputView();
            int[] charsWidth = ((JPanel) outputView).getFontMetrics(((JPanel) outputView).getFont()).getWidths();

            // This loop is not needed for monospaced fonts !
            int maxCharWidth = charsWidth[33];
            // The range 33--126 corresponds to the usual characters in ASCII
            for (int i = 34; i < 126; i++) {
                if (charsWidth[i] > maxCharWidth) {
                    maxCharWidth = charsWidth[i];
                }
            }

            int numberOfLines = getNumberOfLines();
            int promptWidth = ((JPanel) this.getConfiguration().getPromptView()).getPreferredSize().width;

            int numberOfColumns = (outputViewWidth - promptWidth) / maxCharWidth - 1;
            // -1 because of the margin between text prompt and command line text

            System.out.println("scilabLinesUpdate: " + numberOfLines + " " + numberOfColumns);
            if (numberOfLines > 0 && numberOfColumns > 0) {
                GuiManagement.setScilabLines(Math.max(1, numberOfLines), numberOfColumns);
            }
        } else {
            GuiManagement.forceScilabLines(ConsoleOptions.getConsoleDisplay().nbLines, ConsoleOptions.getConsoleDisplay().nbColumns);
        }
        */
    }

    /*
     * Get the number of lines that can be displayed in the visible part of the console
     * @return the number of lines
     */
    public int getNumberOfLines() {
        //System.out.println("getNumberOfLines");
        /*
        // Size of the console
        int outputViewHeight = jSP.getViewport().getExtentSize().height;

        // Size of a char
        OutputView outputView = this.getConfiguration().getOutputView();
        int charHeight = ((JPanel) outputView).getFontMetrics(((JPanel) outputView).getFont()).getHeight();
        int[] charsWidth = ((JPanel) outputView).getFontMetrics(((JPanel) outputView).getFont()).getWidths();

        // This loop is not needed for monospaced fonts !
        int maxCharWidth = charsWidth[0];
        for (int i = 1; i < charsWidth.length; i++) {
            if (charsWidth[i] > maxCharWidth) {
                maxCharWidth = charsWidth[i];
            }
        }

        return outputViewHeight / charHeight - 1; // -1 because of the size of the InputCommandLine
        */
        return 0;
    }

    private int lockOutput = 0;
    /**
     * Clears the console and the output view
     */
    public void clear() {
        lockOutput++;
        outputList.clear();
        sendToHTML("clear");
    }

    /**
     * Clears lines from the end of the output view
     * If nbLines == -1 ==> Called from SwingScilabConsole.getCharWithoutOutput() ([more y or n ?])
     * If nbLines == 0 ==> Clear the InputCommandLine
     * @param nbLines the number of lines to be deleted
     */
    public void clear(int nbLines) {
        //System.out.println("clear: " + nbLines);
        /*
        if (sciConsole.isPreferredSizeSet()) {
            sciConsole.setPreferredSize(null);
            sciConsole.invalidate();
            sciConsole.doLayout();
        }
        */
        // Clear lines in output command view
        //try {
            /*
            // We have to remove the command entered by the user
            int totalNumberOfLines = nbLines + LINE_NUMBER_IN_PROMPT;

            //  We add a space to add a line to make it consistent clc for all mode
            config.getOutputView().append(" ");

            Document outputDoc = ((JEditorPane) config.getOutputView()).getDocument();
            String outputTxt =  outputDoc.getText(0, outputDoc.getLength());

            // Are there enough lines in the output view ?
            String[] allLines = outputTxt.split(StringConstants.NEW_LINE);
            if (allLines.length < totalNumberOfLines) {
                // Delete lines
                config.getOutputView().reset();
                config.getOutputView().append(Messages.gettext("Out of Screen"));
            } else {
                // Delete lines
                int lastEOL;
                for (int i = 0; i < totalNumberOfLines; i++) {
                    outputTxt = outputDoc.getText(0, outputDoc.getLength());
                    lastEOL = outputTxt.lastIndexOf(StringConstants.NEW_LINE);
                    if (lastEOL != -1) {
                        outputDoc.remove(lastEOL, outputDoc.getLength() - lastEOL);
                    }
                }
            }
            */
            // Bring the prompt back to the left
            //config.getOutputView().append("\r");
/*
        } catch (BadLocationException e) {
            e.printStackTrace();
        }
*/
    }

    public void cutAction() {
        sendToHTML("cut");
    }

    public void copyAction() {
        sendToHTML("copy");
    }

    public abstract String getClipboardContents();

    public void pasteAction() {
        sendToHTML("paste", getClipboardContents());
    }
    /**
     * Puts the prompt in the top left corner of the console
     */
    public void toHome() {
        isToHome = true;
    }

    public void setToHome() {
        //System.out.println("setToHome");
        /*
        if (isToHome) {
            Dimension jSPExtSize = jSP.getViewport().getExtentSize();
            int caretH = ((SciInputCommandView) config.getInputCommandView()).getCaretHeight();
            int height = jSPExtSize.height + ((SciPromptView) config.getPromptView()).getParent().getBounds().y - caretH;
            Dimension newDim = new Dimension(sciConsole.getSize().width, height);
            sciConsole.setPreferredSize(newDim);
            sciConsole.invalidate();
            sciConsole.doLayout();
            ((SciOutputView) config.getOutputView()).addComponentListener(new ComponentAdapter() {
                public void componentResized(ComponentEvent evt) {
                    if (evt.getComponent().getSize().height >= sciConsole.getSize().height) {
                        evt.getComponent().removeComponentListener(this);
                        sciConsole.setPreferredSize(null);
                        sciConsole.invalidate();
                        sciConsole.doLayout();
                    }
                }
            });

            isToHome = false;
            jSP.getVerticalScrollBar().getModel().setValue(jSP.getVerticalScrollBar().getModel().getMaximum() - jSP.getVerticalScrollBar().getModel().getExtent());
        }
        */
    }

    /**
     * Gets the user input value
     * @return the value entered by the used
     */
    public int getUserInputValue() {
        try {
            canReadUserInputValue.acquire();
        } catch (InterruptedException e) {
            e.printStackTrace();
        }
        return userInputValue;
    }

    /**
     * Sets the value entered by the user
     * @param userInputValue new value
     */
    public void setUserInputValue(int userInputValue) {
        this.userInputValue = userInputValue;
        canReadUserInputValue.release();
    }

    /**
     * Gets the semaphore protection so that it can be acquired
     * @return the semaphore
     */
    public Semaphore getCanReadUserInputValue() {
        return canReadUserInputValue;
    }

    /**
     * Send commands to be executed by Scilab (after a copy/paste or drag&drop...)
     * @param textToExec all text lines to executed
     * @param displayCmdInOutput flag indicating if the input command has to be displayed in the output view
     * @param storeInHistory flag indicating if the input command has to be stored in the history
     */
    public void sendCommandsToScilab(String textToExec, boolean displayCmdInOutput, boolean storeInHistory) {

        sendToHTML("lock-input");
        String[] linesToExec = textToExec.split("\n");

        for (int i = 0; i < linesToExec.length; ++i) {
            String line = linesToExec[i];

            setInHistory(false);
            if (storeInHistory) {
                HistoryManagement.appendLineToScilabHistory(line);
            }

            setCmdBuffer(linesToExec[i].replace(CR, ""), displayCmdInOutput);
        }
    }

    public void setCmdBuffer(String command, boolean displayFlag) {
        try {
            queue.put(command);
            displayQueue.put(displayFlag);
        } catch (InterruptedException e) {
            e.printStackTrace();
        }
    }

    /**
     * Get the current status of the console
     * If the prompt view is visible, Scilab is waiting for commands
     * @return true is Scilab is waiting for commands
     */
    public boolean isWaitingForInput() {
        //return ((JTextPane) config.getInputCommandView()).isEditable();
        return true;
    }

    /**
     * This methods is used by Scilab to get a new command to execute
     * @return the command to execute
     */
    public String readLine() {
        //unlock input
        sendToHTML("unlock-input");
        String command = null;
        synchronized(this)
        {
            if (disableLock)
            {
                return "";
            }
        }

        try {
            if (concurrentThread == null) {
                concurrentThread = Thread.currentThread();
            } else {
                concurrentThread.interrupt();
            }

            command = queue.take();
            if (displayQueue.take()) {
                append(defaultPrompt + command + LF);
            }
        } catch (InterruptedException e) {
            /*
             * If we have concurrent access let's interrupt the first one, then allow
             * the second to return the command.
             */
            concurrentThread = null;
            return "";
        }
        concurrentThread = null;
        System.out.printf("command: |%s|\n", command);
        return command;
    }

    final public void interruptAndDisable() {
        synchronized(this)
        {
            disableLock = true;
        }

        if (concurrentThread != null) {
            concurrentThread.interrupt();
        }
    }

    /**
     * This method is used to display the prompt
     */
    public abstract void displayPrompt();

    /**
     * Does Scilab have finished its work ?
     * @return true if Scilab is waiting for new commands
     */
    public boolean isWorkDone() {
        return workDone;
    }

    /**
     * Set the font of the Console
     * @param font the font to set
     */
    public void setFont(Font font) {
        sendToHTML("font", font.getFontName(), font.getFamily(), font.getSize(), font.isBold());
        System.out.println(font.getFontName());
        System.out.println(font.getFamily());
        System.out.println(font.getPSName());
    }

    /**
     * Get the font of the Console
     * @return the font
     */
    public Font getFont() {
        return null;
    }

    /**
     * Get the Foreground Color of the Console
     * @return the Foreground Color
     */
    public Color getForeground() {
        //System.out.println("getForeground:" + foreground);
        return foreground;
    }

    /**
     * Get the Background Color of the Console
     * @return the Background Color
     */
    public Color getBackground() {
        //System.out.println("getBackground: " + background);
        return background;
    }

    /**
     * Set the Foreground Color of the Console
     * @param color the Foreground Color
     */
    public void setForeground(Color color) {
        //System.out.println("setForeground:" + color);

        String hexColor = String.format("#%06x", Integer.valueOf(color.getRGB() & 0x00FFFFFF));
        sendToHTML("fgcolor", hexColor);
        /*
        if (sciConsole != null) {
            sciConsole.setForeground(color);

            // Have to update the output view contents with new Foreground
            String txt;
            try {
                Document outputDoc = ((JEditorPane) config.getOutputView()).getDocument();
                txt = outputDoc.getText(0, outputDoc.getLength());
                outputDoc.remove(0, outputDoc.getLength());
                config.getOutputView().append(txt);
            } catch (BadLocationException e) {
                System.out.println(Messages.gettext("Could not change the Console Foreground."));
                return;
            }

            // Update the prompt
            ((SciPromptView) config.getPromptView()).getPromptUI().setForeground(color);
            config.getPromptView().updatePrompt();
        }
        */
    }

    /**
     * Set the Background Color of the Console
     * @param color the Background Color
     */
    public void setBackground(Color color) {
        //System.out.println("setBackground: " + color);

        String hexColor = String.format("#%06x", Integer.valueOf(color.getRGB() & 0x00FFFFFF));
        sendToHTML("bgcolor", hexColor);
        super.setBackground(Color.CYAN);
        /*
        if (sciConsole != null) {
            sciConsole.setBackground(color);
        }
        */
    }

    /**
     * Set the Background Color of the Console
     * @param color the Background Color
     */
    public void setCaretColor(Color color) {
        //System.out.println("setCaretColor: " + color);
        String hexColor = String.format("#%06x", Integer.valueOf(color.getRGB() & 0x00FFFFFF));
        sendToHTML("caret", hexColor);

        /*
        if (sciConsole != null) {
            ((SciInputCommandView) config.getInputCommandView()).setCaretColor(color);
        }
        */
    }

    public void closeConsole() {
        if (devToolsDialog != null) {
            browser_.getDevTools().close(true);
            devToolsDialog.dispose();
            devToolsDialog = null;
        }

        browser_.close(true);
        client_.dispose();
        cefApp_.dispose();
        interruptAndDisable();
    }

    private List<String> outputList = new ArrayList<String>();
    public void append(String data) {
        if (lockOutput != 0) {
            outputList.add(data);
        } else {
            data = data.replaceAll(CRLF, LF);
            sendToHTML("output", data, "monospace");
        }
    }

    public void setInputEditable(boolean status) {
        System.out.println("setInputEditable");
    }

    public void setPromptVisible(boolean status) {
        System.out.println("setPromptVisible");
    }

    public void setPrompt(String prompt) {
        defaultPrompt = prompt;
        sendToHTML("prompt", prompt);
    }

    public String getSelectedText() {
        return selectedText;
    }

    public void selectAll() {
        sendToHTML("selectall");
    }

    public void setMaxSize(int number) {
        maxNumberOfLines = Math.max(1, number);
        System.out.printf("maxNumberOfLines: %d\n", maxNumberOfLines);
    }

    private void sendQueue() {
        for (int i = 0; i < waitingQueue.size(); ++i) {
            browser_.executeJavaScript(waitingQueue.get(i), "localhost", 1);
        }

        waitingQueue.clear();
    }

    //history manager
    public String getTmpEntry() {
        return HistoryManagement.getSearchedTokenInScilabHistory();
    }

    public void setTmpEntry(String currentCommandLine) {
        if (currentCommandLine != null && currentCommandLine.trim().equals("")) {
            HistoryManagement.resetSearchedTokenInScilabHistory();
            HistoryManagement.setSearchedTokenInScilabHistory("");
        } else {
            HistoryManagement.resetSearchedTokenInScilabHistory();
            HistoryManagement.setSearchedTokenInScilabHistory(currentCommandLine);
        }
    }

    private boolean isInHistory = false;
    public boolean isInHistory() {
        /* Nothing to do in because Scilab core does the work */
        return isInHistory;
    }

    public void setInHistory(boolean status) {
        /* Nothing to do in because Scilab core does the work */
        isInHistory = status;
    }

    public String getNextEntry(String beg) {
        if (beg != null && !beg.equals(HistoryManagement.getSearchedTokenInScilabHistory())) {
            HistoryManagement.setSearchedTokenInScilabHistory(beg);
        }
        return HistoryManagement.getNextLineInScilabHistory();
    }

    private String getPreviousEntry(String beg) {
        if (beg != null && !beg.equals(HistoryManagement.getSearchedTokenInScilabHistory())) {
            HistoryManagement.setSearchedTokenInScilabHistory(beg);
        }

        return HistoryManagement.getPreviousLineInScilabHistory();
    }

    private String historyNext(String beg, boolean forceReset) {

        if (forceReset) {
            setInHistory(false);
        }

        if (isInHistory() == false) {
            setInHistory(true);
            setTmpEntry(beg);
        }

        String history = getNextEntry(getTmpEntry());
        if (history == null) {
            history = getTmpEntry();
            setTmpEntry(null);
            setInHistory(false);
        }

        return history;
    }

    private String historyPrevious(String beg, boolean forceReset) {

        if (forceReset) {
            setInHistory(false);
        }

        if (isInHistory() == false) {
            setInHistory(true);
            setTmpEntry(beg);
        }

        String history = getPreviousEntry(getTmpEntry());
        if (history == null) {
            history = getTmpEntry();
            setTmpEntry(null);
            setInHistory(false);
        }

        return history;
    }

    public String completion(String entry, int caret) {
        CompletionEntries entries = null;

        String filePart = getFilePart(entry, caret);
        String[] scilabFilesDictionary = Completion.searchFilesDictionary(filePart);
        if (scilabFilesDictionary != null) {
            entries = new CompletionEntries(filePart);
            ArrayList<String> files = new ArrayList<String>();
            ArrayList<String> directories = new ArrayList<String>();
            separateFilesDirectories(scilabFilesDictionary, files, directories);
            entries.add(Messages.gettext("File"), files);
            entries.add(Messages.gettext("Directory"), directories);
        } else {
            String searchedPattern = getPart(entry, caret);
            entries = new CompletionEntries(searchedPattern);
            String[] scilabFieldsDictionary = Completion.searchFieldsDictionary(entry, searchedPattern);
            if (scilabFieldsDictionary != null) {
                entries.add("field", scilabFieldsDictionary);
            } else {
                entries.add(Messages.gettext("command"), Completion.searchCommandsDictionary(searchedPattern));
                entries.add(Messages.gettext("function"), Completion.searchFunctionsDictionary(searchedPattern));
                entries.add(Messages.gettext("handle property"), Completion.searchHandleGraphicsPropertiesDictionary(searchedPattern));
                entries.add(Messages.gettext("macro"), Completion.searchMacrosDictionary(searchedPattern));
                entries.add(Messages.gettext("variable"), Completion.searchVariablesDictionary(searchedPattern));
                entries.add(Messages.gettext("arguments validator"), Completion.searchMustBeDictionary(searchedPattern));
            }
        }

        return entries.toJson();
    }

    public void separateFilesDirectories(String[] scilabFilesDictionary, ArrayList<String> filesDictionary, ArrayList<String> directoriesDictionary) {
        String fileSep = System.getProperty("file.separator");
        for (String word : scilabFilesDictionary) {
            if (word.endsWith(fileSep)) {
                directoriesDictionary.add(new String(word));
            } else {
                filesDictionary.add(new String(word));
            }
        }
    }

    public String getFilePart(String command, int caret) {
        String returnLine = null;

        String lineToParse = command.substring(0, caret);
        if (lineToParse.length() > 0) {
            returnLine = Completion.getFilePartLevel(lineToParse);
        }

        return returnLine;
    }

    public String getPart(String command, int caret) {
        String returnLine = "";

        String lineToParse = command.substring(0, caret);
        if (lineToParse.length() > 0) {
            returnLine = Completion.getPartLevel(lineToParse);
        }

        return returnLine;
    }

    public <T, U, V, W> void sendToHTML(String type) {
        sendToHTML(type, null, null, null, null);
    }

    public <T, U, V, W> void sendToHTML(String type, T data1) {
        sendToHTML(type, data1, null, null, null);
    }

    public <T, U, V, W> void sendToHTML(String type, T data1, U data2) {
        sendToHTML(type, data1, data2, null, null);
    }

    public <T, U, V, W> void sendToHTML(String type, T data1, U data2, V data3) {
        sendToHTML(type, data1, data2, data3, null);
    }

    public <T, U, V, W> void sendToHTML(String type, T data1, U data2, V data3, W data4) {
        ConsoleMessage<T, U, V, W> msg = new ConsoleMessage<T, U, V, W>(type, data1, data2, data3, data4);
        String code = String.format("fromJava(%s)", msg.toJson());
        if (ready) {
            browser_.executeJavaScript(code, "localhost", 1);
        } else {
            waitingQueue.add(code);
        }
    }

    public void openDevTools() {
        if (devToolsDialog == null) {
            devToolsDialog = new JFrame();
            devToolsDialog.setDefaultCloseOperation(WindowConstants.HIDE_ON_CLOSE);
            devToolsDialog.setSize(800, 600);
            devToolsDialog.add(browser_.getDevTools().getUIComponent());
            devToolsDialog.setVisible(true);
        } else {
            //just toogle visibility
            devToolsDialog.setVisible(!devToolsDialog.isVisible());
        }
    }

    public abstract void helpOnTheKeyword();

    public void setDragInProgress(boolean inProgress) {
        if (inProgress) {
            BufferedImage sc = null;
            Rectangle r = browser_.getUIComponent().getBounds();
            Point pt = new Point(browser_.getUIComponent().getLocation());
            SwingUtilities.convertPointToScreen(pt, browser_.getUIComponent());
            r.setLocation(pt);
            try {
                sc = new Robot().createScreenCapture(r);
            } catch (AWTException e) {
                e.printStackTrace();
            }

            fakeBrowser.setImage(sc);
            add(fakeBrowser, BorderLayout.CENTER);
            remove(browser_.getUIComponent());
        } else {
            add(browser_.getUIComponent(), BorderLayout.CENTER);
            remove(fakeBrowser);
        }
    }
}
