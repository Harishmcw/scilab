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

import java.awt.BorderLayout;
import java.awt.Color;
import java.awt.Font;
import java.awt.Dimension;
import java.awt.MouseInfo;
import java.awt.Point;

import java.util.Arrays;
import java.util.Map;
import java.util.ArrayList;
import java.util.List;
import java.util.concurrent.Semaphore;
import java.util.concurrent.BlockingQueue;
import java.util.concurrent.LinkedBlockingQueue;

import javax.swing.JPanel;
import javax.swing.JFrame;
import javax.swing.KeyStroke;
import javax.swing.BorderFactory;
import javax.swing.WindowConstants;
import javax.swing.SwingUtilities;

import org.scilab.modules.commons.xml.ScilabXMLUtilities;
import org.scilab.modules.commons.xml.XConfiguration;

import java.awt.event.FocusEvent;
import java.awt.event.FocusListener;
import java.awt.event.WindowAdapter;
import java.awt.event.WindowEvent;

import org.scilab.modules.commons.ScilabConstants;

import org.cef.CefApp;
import org.cef.CefClient;
import org.cef.CefSettings;
import org.cef.browser.CefBrowser;
import org.cef.browser.CefFrame;
import org.cef.browser.CefMessageRouter;
import org.cef.browser.CefMessageRouter.CefMessageRouterConfig;
import org.cef.handler.CefMessageRouterHandlerAdapter;
import org.cef.handler.CefContextMenuHandlerAdapter;
import org.cef.handler.CefFocusHandler;
import org.cef.callback.CefQueryCallback;
import org.cef.callback.CefContextMenuParams;
import org.cef.callback.CefMenuModel;

/**
 * Main class for Scilab Console based on Generic Console from Artenum
 * @author Vincent COUVERT
 */
public abstract class SciConsole extends JPanel {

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

    //Input
    private boolean disableLock = false;
    private Thread concurrentThread = null;
    private String defaultPrompt;

    /**
     * Constructor
     * @param configFilePath the configuration file to use
     */
    public SciConsole() {
        super(new BorderLayout());

        ready = false;
        boolean useOSR = false;
        if (cefApp_ == null) {
            CefSettings settings = new CefSettings();
            settings.windowless_rendering_enabled = useOSR;
            settings.log_severity = CefSettings.LogSeverity.LOGSEVERITY_DISABLE;
            cefApp_ = CefApp.getInstance(settings);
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
                System.out.println("focus gained");
                requestFocus();
            }

            public void focusLost(FocusEvent e) {
                sendToHTML("blur");
            }
        });

        // add listener from javascript
        client_.addMessageRouter(CefMessageRouter.create(new CefMessageRouterConfig("Scilab", "ScilabAbort"), new CefMessageRouterHandlerAdapter() {
            @Override
            public boolean onQuery(CefBrowser browser_, CefFrame frame, long queryId, String request, boolean persistent, CefQueryCallback callback) {
                String[] req = request.split("::", -1);
                System.out.println("onQuery: " + request);
                System.out.println("type: " + req[0]);
                switch(req[0]) {
                    case "ready":
                        JFrame topFrame = (JFrame) SwingUtilities.getWindowAncestor(getMe());
                        topFrame.addWindowListener(new WindowAdapter() {
                            public void windowClosing(WindowEvent e) {
                                closeConsole();
                            }
                        });
                        ready = true;
                        sendQueue();
                        return true;
                    case "contextmenu":
                        getComponentPopupMenu().setLocation(MouseInfo.getPointerInfo().getLocation());
                        getComponentPopupMenu().setVisible(true);
                        return true;
                    case "reload":
                        browser_.reloadIgnoreCache();
                        return true;
                    case "focus":
                        requestFocus();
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
                    case "input":
                        String command = null;
                        if (req.length > 2) {
                            command = String.join("::", Arrays.copyOfRange(req, 1, req.length));
                        } else {
                            command = req[1];
                        }

                        sendCommandsToScilab(command, true, true);
                        return true;
                    default:
                        return false;
                }
            }
        }));

        setMaxSize(10000);
        setBorder(BorderFactory.createEmptyBorder(0, 0, 0, 0));
        setPreferredSize(new Dimension(100, 10));
        add(BorderLayout.CENTER, browser_.getUIComponent());


        /*
        try {
            Class hsf = Class.forName("org.scilab.modules.gui.utils.HelpSearchField");
            Constructor constructor = hsf.getConstructor(JPanel.class, JTextComponent.class);
            searchField = constructor.newInstance(this, (SciOutputView) config.getOutputView());
        } catch (Exception e) { }
        */

        XConfiguration.addXConfigurationListener(new org.scilab.modules.console.ConsoleConfiguration(this));

        setForeground(ConsoleOptions.getConsoleColor().foreground);
        setBackground(ConsoleOptions.getConsoleColor().background);
        setFont(ConsoleOptions.getConsoleFont().font);
        setCaretColor(ConsoleOptions.getConsoleColor().cursor);
        setKeyStrokeAction();
    }

    public SciConsole getMe() {
        return this;
    }

    public void configurationChanged(org.scilab.modules.console.ConsoleConfiguration.Conf conf) {
        /*
        if (conf.color) {
            sciConsole.setForeground(ConsoleOptions.getConsoleColor().foreground);
            sciConsole.setBackground(ConsoleOptions.getConsoleColor().background);
            setCaretColor(ConsoleOptions.getConsoleColor().cursor);
        }
        if (conf.font) {
            sciConsole.setFont(ConsoleOptions.getConsoleFont().font);
        }
        if (conf.display) {
            ((SciOutputView) config.getOutputView()).setMaxSize(ConsoleOptions.getConsoleDisplay().maxOutputLines);
            scilabLinesUpdate();
        }
        if (conf.keymap) {
            actionKeys = null;
            setKeyStrokeAction();
        }
        */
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
    private void setKeyStrokeAction() {
        /*
        Map<KeyStroke, String> map = getActionKeys();
        ClassLoader loader = ClassLoader.getSystemClassLoader();

        for (Map.Entry<KeyStroke, String> entry : map.entrySet()) {
            KeyStroke key = entry.getKey();
            String actionName = entry.getValue();
            if (actionName.equals("console-search-field") && searchField != null) {
                try {
                    Method sks = searchField.getClass().getMethod("setKeyStroke", KeyStroke.class);
                    sks.invoke(searchField, key);
                } catch (Exception e) { }
            }
            String action = actionToName.get(actionName);
            if (action != null) {
                try {
                    Class clazz = loader.loadClass(action);
                    Constructor constructor = clazz.getConstructor(new Class[0]);
                    Object act = constructor.newInstance(new Object[0]);
                    ((ConsoleAction) act).setConfiguration(config);
                    ((SciInputCommandView) config.getInputCommandView()).getInputMap().put(key, act);
                } catch (ClassNotFoundException e) {
                    System.err.println("No action: " + action);
                } catch (InstantiationException e) {
                    System.err.println("Problem to instantiate in action: " + action);
                } catch (NoSuchMethodException e) {
                    System.err.println("No valid constructor in action: " + action);
                } catch (IllegalAccessException e) {
                    System.err.println("The constructor must be public: " + action);
                } catch (InvocationTargetException e) {
                    System.err.println("The constructor in " + action + " threw an exception :");
                    e.printStackTrace();
                }
            }
        }
        */
    }

    /**
     * Updates Scilab internal variables containing the size of the console
     * These variables are used to format data before displaying it
     */
    public void scilabLinesUpdate() {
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

    /**
     * Get the number of lines that can be displayed in the visible part of the console
     * @return the number of lines
     */
    public int getNumberOfLines() {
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

    /**
     * Updates the scroll bars according to the contents
     */
    public void updateScrollPosition() {
        /*
        // Update the scrollbar properties
        jSP.getVerticalScrollBar().setBlockIncrement(jSP.getViewport().getExtentSize().height);
        jSP.getHorizontalScrollBar().setBlockIncrement(jSP.getViewport().getExtentSize().width);
        SwingUtilities.invokeLater(new Runnable() {
            public void run() {
                jSP.getVerticalScrollBar().getModel().setValue(jSP.getVerticalScrollBar().getModel().getMaximum() - jSP.getVerticalScrollBar().getModel().getExtent());
            }
        });
        */
    }

    /**
     * Clears the console and the output view
     */
    public void clear() {
        /*
        if (sciConsole.isPreferredSizeSet()) {
            sciConsole.setPreferredSize(null);
            sciConsole.invalidate();
            sciConsole.doLayout();
        }

        try {
            config.getInputCommandViewStyledDocument().remove(0, config.getInputCommandViewStyledDocument().getLength());
        } catch (BadLocationException e) {
            e.printStackTrace();
        }
        config.getOutputView().reset();
        */
    }

    /**
     * Clears lines from the end of the output view
     * If nbLines == -1 ==> Called from SwingScilabConsole.getCharWithoutOutput() ([more y or n ?])
     * If nbLines == 0 ==> Clear the InputCommandLine
     * @param nbLines the number of lines to be deleted
     */
    public void clear(int nbLines) {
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

    /**
     * Puts the prompt in the top left corner of the console
     */
    public void toHome() {
        isToHome = true;
    }

    public void setToHome() {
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

        System.out.println("commands: " + textToExec);

        sendToHTML("lock-input");
        String[] linesToExec = textToExec.split("\n");

        for (int i = 0; i < linesToExec.length; ++i) {
            String line = linesToExec[i];

            if (displayCmdInOutput) {
                sendToHTML("output", line);
            }

            if (storeInHistory) {
                //store in history
            }

            setCmdBuffer(linesToExec[i].replace(CR, ""), displayCmdInOutput);
            System.out.println("exec command: " + line);

        }

        sendToHTML("unlock-input");

        /*

        a = 2000;
        sleep(a);
        atBottom = true;
        this.setCursor(Cursor.getPredefinedCursor(Cursor.WAIT_CURSOR));

        while (nbStatements < linesToExec.length) {
            // This loop contains code very similar to the code of ValidationAction.java
            InputParsingManager inputParsingManager = config.getInputParsingManager();
            PromptView promptView = config.getPromptView();

            // Reset command line
            inputParsingManager.reset();

            // Reset history settings
            config.getHistoryManager().setInHistory(false);

            // Hide the prompt and command line
            config.getInputCommandView().setEditable(false);
            ((SciInputCommandView) config.getInputCommandView()).getCaret().setVisible(false);

            config.getPromptView().setVisible(false);

            // Remove the prompt if present at the beginning of the text to execute
            // Bug 3002 fix: this "functionality" has been removed because:
            // - Remove the --> even if not from paste action
            // - Does not remove pause prompts

            // Store the command in the buffer so that Scilab can read it
            if (linesToExec[nbStatements].length() > MAX_CMD_LENGTH) {
                config.getOutputView().append(String.format(Messages.gettext("Command is too long (more than %d characters long): could not send it to Scilab\n"), MAX_CMD_LENGTH));
                ((SciInputCommandView) config.getInputCommandView()).setCmdBuffer("", false);
                return;
            }

            ((SciInputCommandView) config.getInputCommandView())
            .setCmdBuffer(linesToExec[nbStatements].replace(BACKSLASH_R, ""), displayCmdInOutput);
            if (storeInHistory) {
                ((SciHistoryManager) config.getHistoryManager()).addEntry(linesToExec[nbStatements].replace(BACKSLASH_R, ""));
            }
            nbStatements++;
        }
        */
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
        /*
        InputCommandView inputCmdView = this.getConfiguration().getInputCommandView();

        getConfiguration().getOutputView().setCaretPositionToEnd();

        displayPrompt();

        // Display Cursor to show Scilab is available.
        this.setCursor(Cursor.getPredefinedCursor(Cursor.DEFAULT_CURSOR));

        // Reads the buffer
        return ((SciInputCommandView) inputCmdView).getCmdBuffer();
        */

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
                /*
                OutputView outputView = console.getConfiguration().getOutputView();
                PromptView promptView = console.getConfiguration().getPromptView();
                outputView.append(StringConstants.NEW_LINE + promptView.getDefaultPrompt() + command + StringConstants.NEW_LINE);
                */

                append(LF + defaultPrompt + command + LF);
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
        return command;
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
        /*
        if (sciConsole != null && !font.equals(getFont())) {
            sciConsole.setFont(font);

            // Have to update the output view contents with new font
            String txt;
            try {
                Document outputDoc = ((JEditorPane) config.getOutputView()).getDocument();
                txt = outputDoc.getText(0, outputDoc.getLength());
                outputDoc.remove(0, outputDoc.getLength());
                config.getOutputView().append(txt);
            } catch (BadLocationException e) {
                System.err.println(Messages.gettext("Could not change the Console Font."));
                return;
            }

            // Update the prompt
            ((SciPromptView) config.getPromptView()).getPromptUI().setFont(font);
            config.getPromptView().updatePrompt();
            scilabLinesUpdate();
        }
        */
    }

    /**
     * Get the font of the Console
     * @return the font
     */
    public Font getFont() {
        /*
        if (sciConsole != null) {
            return ((SciPromptView) config.getPromptView()).getPromptUI().getFont();
        } else {
            return null;
        }
        */
        return null;
    }

    /**
     * Get the Foreground Color of the Console
     * @return the Foreground Color
     */
    public Color getForeground() {
        /*
        if (sciConsole != null) {
            return sciConsole.getForeground();
        } else {
            return null;
        }
        */
        return null;
    }

    /**
     * Get the Background Color of the Console
     * @return the Background Color
     */
    public Color getBackground() {
        /*
        if (sciConsole != null) {
            return sciConsole.getBackground();
        } else {
            return null;
        }
        */
        return null;
    }

    /**
     * Set the Foreground Color of the Console
     * @param color the Foreground Color
     */
    public void setForeground(Color color) {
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

        client_.dispose();
    }

    public void append(String data) {
        data = data.replaceAll(CRLF, LF);
        System.out.printf("<%s>\n", data);
        boolean bWithCR = data.contains("\r");
        if (bWithCR) {
            System.out.println("CR");
        }

        if (lastEOL == false && data.equals(LF)) {
            System.out.println("LF1");
            lastEOL = true;
            return;
        }

        String[] lines = data.split("\n");
        for (int i = 0; i < lines.length; ++i) {
            if (lastEOL == false) {
                System.out.printf("NOCR [%s]", lines[i]);
                sendToHTML("output", lines[i], false);
            } else {
                System.out.printf("[%s]\n", lines[i]);
                sendToHTML("output", lines[i], true);
            }

            lastEOL = true;
        }

        lastEOL = data.endsWith(LF);
        if (lines.length == 0 && lastEOL) {
            System.out.println("LF2");
            sendToHTML("output", "", true);
            lastEOL = false;
        }

    }

    public void setInputEditable(boolean status) {

    }

    public void setPromptVisible(boolean status) {

    }

    public void setPrompt(String prompt) {
        defaultPrompt = prompt;
        System.out.println("defaultPrompt: " + defaultPrompt);
        //this.getConfiguration().getPromptView().setDefaultPrompt(prompt);
    }

    public void setMaxSize(int number) {
        maxNumberOfLines = Math.max(1, number);
    }

    private void sendQueue() {
        for (int i = 0; i < waitingQueue.size(); ++i) {
            browser_.executeJavaScript(waitingQueue.get(i), "localhost", 1);
        }

        waitingQueue.clear();
    }

    private void displayLineBufferHtml(String buff, String style) {
        System.out.println("!" + buff + "!");
        if (ready == false) {
            waitingQueue.add(buff);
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
        String code = String.format("fromJava(" + msg.toJson() + ")");
        if (ready) {
            browser_.executeJavaScript(code, "localhost", 1);
        } else {
            waitingQueue.add(code);
        }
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
