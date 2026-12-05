/*
 * MIT License
 *
 * Copyright (C) 2024, DragonDreams GmbH (info@dragondreams.ch)
 *
 * Permission is hereby granted, free of charge, to any person obtaining a copy
 * of this software and associated documentation files (the "Software"), to deal
 * in the Software without restriction, including without limitation the rights
 * to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
 * copies of the Software, and to permit persons to whom the Software is
 * furnished to do so, subject to the following conditions:
 *
 * The above copyright notice and this permission notice shall be included in all
 * copies or substantial portions of the Software.
 *
 * THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
 * IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
 * FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
 * AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
 * LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
 * OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
 * SOFTWARE.
 */

#include "igdeWindowMain.h"
#include "igdeDialogNewGameProject.h"
#include "igdeDialogProjectSettings.h"
#include "igdeDialogSettings.h"
#include "igdeDialogStartUp.h"
#include "igdeSharedFontList.h"
#include "../engine/igdeScriptModule.h"
#include "../environment/igdeEnvironmentIGDE.h"
#include "../loadsave/igdeLoadSaveSystem.h"
#include "../loadsave/igdeLoadTemplate.h"
#include "../module/igdeEditorModuleManager.h"
#include "../module/igdeEditorModuleDefinition.h"
#include "../template/igdeTemplate.h"

#include <deigde/deigde_configuration.h>
#include <deigde/engine/igdeEngineController.h>
#include <deigde/engine/textureProperties/igdeXMLLoadTexturePropertyList.h>
#include <deigde/logger/igdeLoggerHistory.h>
#include <deigde/gui/igdeApplication.h>
#include <deigde/gui/igdeStepableTask.h>
#include <deigde/gui/igdeCommonDialogs.h>
#include <deigde/gui/igdeButton.h>
#include <deigde/gui/igdeContainer.h>
#include <deigde/gui/igdeEditorWindow.h>
#include <deigde/gui/igdeSwitcher.h>
#include <deigde/gui/igdeTimer.h>
#include <deigde/gui/igdeToggleButton.h>
#include <deigde/gui/igdeToolBarDock.h>
#include <deigde/gui/igdeToolBar.h>
#include <deigde/gui/igdeStatusBar.h>
#include <deigde/gui/igdeProgressBar.h>
#include <deigde/gui/igdeUIHelper.h>
#include <deigde/gui/igdeWidget.h>
#include <deigde/gui/dialog/igdeDialog.h>
#include <deigde/gui/dialog/igdeDialogTexturePropertyList.h>
#include <deigde/gui/enginestatus/igdeDialogEngine.h>
#include <deigde/gui/event/igdeAction.h>
#include <deigde/gui/filedialog/igdeFilePattern.h>
#include <deigde/gui/layout/igdeContainerBorder.h>
#include <deigde/gui/layout/igdeContainerFlow.h>
#include <deigde/gui/layout/igdeContainerSplitted.h>
#include <deigde/gui/logger/igdeWindowLogger.h>
#include <deigde/gui/menu/igdeMenuBar.h>
#include <deigde/gui/menu/igdeMenuCascade.h>
#include <deigde/gui/menu/igdeMenuCommand.h>
#include <deigde/gui/menu/igdeMenuOption.h>
#include <deigde/gui/menu/igdeMenuSeparator.h>
#include <deigde/gui/resources/igdeIcon.h>
#include <deigde/gui/theme/igdeGuiTheme.h>
#include <deigde/gui/theme/propertyNames.h>
#include <deigde/gui/theme/themeNames.h>
#include <deigde/gameproject/igdeGameProject.h>
#include <deigde/gamedefinition/igdeGDCategory.h>
#include <deigde/gamedefinition/igdeGameDefinition.h>
#include <deigde/gamedefinition/class/igdeGDClass.h>
#include <deigde/gamedefinition/class/igdeGDClassManager.h>
#include <deigde/gamedefinition/class/component/igdeGDCComponent.h>
#include <deigde/gamedefinition/skin/igdeGDSkin.h>
#include <deigde/gamedefinition/skin/igdeGDSkinManager.h>
#include <deigde/gamedefinition/sky/igdeGDSky.h>
#include <deigde/gamedefinition/sky/igdeGDSkyManager.h>
#include <deigde/gamedefinition/preview/igdeGDPreviewManager.h>
#include <deigde/gamedefinition/property/igdeGDProperty.h>
#include <deigde/gamedefinition/igdeXMLGameDefinition.h>
#include <deigde/gamedefinition/igdeXMLElementClass.h>
#include <deigde/module/igdeEditorModule.h>

#include <dragengine/deEngine.h>
#include <dragengine/app/deOS.h>
#include <dragengine/common/collection/decGlobalFunctions.h>
#include <dragengine/common/exceptions.h>
#include <dragengine/common/utils/decTimer.h>
#include <dragengine/common/file/decBaseFileReader.h>
#include <dragengine/common/file/decDiskFileReader.h>
#include <dragengine/common/file/decBaseFileWriter.h>
#include <dragengine/common/file/decPath.h>
#include <dragengine/common/string/decStringList.h>
#include <dragengine/common/string/unicode/decUnicodeStringList.h>
#include <dragengine/errortracing/deErrorTrace.h>
#include <dragengine/filesystem/deVirtualFileSystem.h>
#include <dragengine/filesystem/deVFSDiskDirectory.h>
#include <dragengine/filesystem/deVFSContainer.h>
#include <dragengine/filesystem/deVFSRedirect.h>

#include <dragengine/filesystem/deCollectDirectorySearchVisitor.h>
#include <dragengine/filesystem/deCollectFileSearchVisitor.h>
#include <dragengine/logger/deLoggerConsoleColor.h>
#include <dragengine/logger/deLoggerFile.h>
#include <dragengine/logger/deLoggerChain.h>
#include <dragengine/logger/deLogger.h>
#include <dragengine/resources/collider/deCollider.h>
#include <dragengine/resources/model/deModel.h>
#include <dragengine/resources/model/deModelManager.h>
#include <dragengine/resources/rig/deRig.h>
#include <dragengine/resources/rig/deRigBuilder.h>
#include <dragengine/resources/rig/deRigManager.h>
#include <dragengine/resources/skin/deSkin.h>
#include <dragengine/resources/skin/deSkinManager.h>
#include <dragengine/resources/world/deWorld.h>


// Definitions
////////////////

#define LOGSOURCE "IGDE"



// Actions
////////////

class cActionBase : public igdeAction{
protected:
	igdeWindowMain &pWindow;
	
public:
	typedef deTObjectReference<cActionBase> Ref;
	cActionBase(igdeWindowMain &window, const char *text, igdeIcon *icon, const char *description,
		int modifiers = deInputEvent::esmNone, deInputEvent::eKeyCodes keyCode = deInputEvent::ekcUndefined,
		deInputEvent::eKeyCodes mnemonic = deInputEvent::ekcUndefined) :
	igdeAction(text, icon, description, mnemonic, igdeHotKey(modifiers, keyCode)),
	pWindow(window){}
	
	cActionBase(igdeWindowMain &window, const char *text, igdeIcon *icon,
		const char *description, deInputEvent::eKeyCodes mnemonic) :
	igdeAction(text, icon, description, mnemonic),
	pWindow(window){}
};


class cActionGameNew : public cActionBase{
public:
	typedef deTObjectReference<cActionGameNew> Ref;
	
	explicit cActionGameNew(igdeWindowMain &window) : cActionBase(window,
		"@Igde.MainWindow.Action.GameNew", window.GetIconGameNew(), "@Igde.MainWindow.Action.GameNew.ToolTip", deInputEvent::ekcN){}
	
	void OnAction() override{
		// RequestSaveDocuments returns true if user wants to continue creating a new project.
		// this can mean to save the documents first or to not save them first.
		if(pWindow.RequestSaveDocuments("@Igde.MainWindow.RequestSave.NewGameProject", nullptr)){
			pWindow.CreateNewGameProject();
		}
	}
};


class cActionGameOpen : public cActionBase{
public:
	typedef deTObjectReference<cActionGameOpen> Ref;
	
	explicit cActionGameOpen(igdeWindowMain &window) : cActionBase(window,
		"@Igde.MainWindow.Action.GameOpen", window.GetIconGameOpen(), "@Igde.MainWindow.Action.GameOpen.ToolTip", deInputEvent::ekcO){}
	
	void OnAction() override{
		// RequestSaveDocuments returns true if user wants to continue creating open a project.
		// this can mean to save the documents first or to not save them first.
		if(!pWindow.RequestSaveDocuments("@Igde.MainWindow.RequestSave.OpenGameProject", nullptr)){
			return;
		}
		
		decString filename(pWindow.GetGameProject() ? pWindow.GetGameProject()->GetFilePath() : decString());
		if(igdeCommonDialogs::GetFileOpen(pWindow, "@Igde.MainWindow.DialogOpenProject.Title",
		pWindow.GetLoadSaveSystem()->GetOpenFilePatternList(igdeLoadSaveSystem::efplGameProject), filename)){
			pWindow.LoadGameProject(filename);
		}
	}
};


class cActionGameOpenRecent : public cActionBase{
private:
	const decString pFilename;
	
	static decString BuildText(const char *filename){
		decPath path(decPath::CreatePathNative(filename));
		const decString filetitle(path.GetLastComponent());
		
		path.RemoveLastComponent();
		const decString directory(path.GetPathNative());
		
		decString text;
		text.Format("%s [%s]", filetitle.GetString(), directory.GetString());
		return text;
	}
	
public:
	typedef deTObjectReference<cActionGameOpenRecent> Ref;
	
	cActionGameOpenRecent(igdeWindowMain &window, const char *filename) :
	cActionBase(window, BuildText(filename), nullptr, "@Igde.MainWindow.Action.GameOpenRecent.ToolTip"),
	pFilename(filename){}
	
	void OnAction() override{
		// RequestSaveDocuments returns true if user wants to continue creating open a project.
		// this can mean to save the documents first or to not save them first.
		if(pWindow.RequestSaveDocuments("@Igde.MainWindow.RequestSave.OpenGameProject", nullptr)){
			// WARNING loading a game does change the recent games menu. to avoid troubles
			//         the filename is safe-guarded locally to not cause trashed memory
			const decString filename(pFilename);
			pWindow.LoadGameProject(filename);
		}
	}
};


class cActionGameSaveAs : public cActionBase{
public:
	typedef deTObjectReference<cActionGameSaveAs> Ref;
	
	explicit cActionGameSaveAs(igdeWindowMain &window) : cActionBase(window,
		"@Igde.MainWindow.Action.GameSaveAs", window.GetIconGameSaveAs(), "@Igde.MainWindow.Action.GameSaveAs.ToolTip",
		deInputEvent::ekcA){}
	
	void OnAction() override{
		if(!pWindow.GetGameProject()){
			return;
		}
		
		decString filename(pWindow.GetGameProject()->GetFilePath());
		if(igdeCommonDialogs::GetFileOpen(pWindow, "@Igde.MainWindow.DialogSaveProject.Title",
		pWindow.GetLoadSaveSystem()->GetSaveFilePatternList(igdeLoadSaveSystem::efplGameProject), filename)){
			pWindow.SaveGameProject(filename);
		}
	}
	
	void Update() override{
		SetEnabled(pWindow.GetGameProject() != nullptr);
	}
};


class cActionGameSave : public cActionGameSaveAs{
public:
	typedef deTObjectReference<cActionGameSave> Ref;
	
	explicit cActionGameSave(igdeWindowMain &window) : cActionGameSaveAs(window){
		SetText("@Igde.MainWindow.Action.GameSave");
		SetDescription("@Igde.MainWindow.Action.GameSave.ToolTip");
		//SetHotKey( igdeHotKey( deInputEvent::esmControl, deInputEvent::ekcS ) );
		SetMnemonic(deInputEvent::ekcS);
		SetIcon(window.GetIconGameSave());
	}
	
	void OnAction() override{
		igdeGameProject * const project = pWindow.GetGameProject();
		if(project->GetChanged()){
			pWindow.SaveGameProject(project->GetFilePath());
		}
	}
	
	void Update() override{
		SetEnabled(pWindow.GetGameProject() && pWindow.GetGameProject()->GetChanged());
	}
};


class cActionGameSettings : public cActionBase{
public:
	typedef deTObjectReference<cActionGameSettings> Ref;
	
	explicit cActionGameSettings(igdeWindowMain &window) : cActionBase(window,
		"@Igde.MainWindow.Action.GameSettings", nullptr, "@Igde.MainWindow.Action.GameSettings.ToolTip", deInputEvent::ekcT){}
	
	void OnAction() override{
		igdeDialogProjectSettings::Ref dialog(igdeDialogProjectSettings::Ref::New(pWindow));
		if(dialog->Run(&pWindow)
		&& ((igdeDialogProjectSettings&)(igdeDialog&)dialog).GetBaseGameDefsChanged()){
			pWindow.OnProjectGameDefinitionChanged();
		}
	}
	
	void Update() override{
		SetEnabled(pWindow.GetGameProject() != nullptr);
	}
};


class cActionGameReloadXMLElementClasses : public cActionBase{
public:
	typedef deTObjectReference<cActionGameReloadXMLElementClasses> Ref;
	
	explicit cActionGameReloadXMLElementClasses(igdeWindowMain &window) : cActionBase(window,
		"@Igde.MainWindow.Action.GameReloadXMLElementClasses", window.GetIconGameReloadXMLElementClasses(),
		"@Igde.MainWindow.Action.GameReloadXMLElementClasses.ToolTip"){}
	
	void OnAction() override{
		if(!pWindow.IsSyncGameDefTaskRunning()){
			pWindow.ReloadXMLElementClasses();
		}
	}
	
	void Update() override{
		SetEnabled(!pWindow.IsSyncGameDefTaskRunning());
	}
};


class cActionGameQuit : public cActionBase{
public:
	typedef deTObjectReference<cActionGameQuit> Ref;
	
	explicit cActionGameQuit(igdeWindowMain &window) : cActionBase(window,
		"@Igde.MainWindow.Action.GameQuit", window.GetIconGameExit(), "@Igde.MainWindow.Action.GameQuit.ToolTip", deInputEvent::ekcQ){}
	
	void OnAction() override{
		if(pWindow.QuitRequest()){
			pWindow.Close();
		}
	}
};


class cActionSettingsEngine : public cActionBase{
public:
	typedef deTObjectReference<cActionSettingsEngine> Ref;
	
	explicit cActionSettingsEngine(igdeWindowMain &window) : cActionBase(window,
		"@Igde.MainWindow.Action.SettingsEngine", window.GetIconSettingsEngine(),
		"@Igde.MainWindow.Action.SettingsEngine.ToolTip", deInputEvent::ekcE){}
	
	void OnAction() override{
		igdeDialogEngine::Ref::New(pWindow)->Run(&pWindow);
	}
};


class cActionSettingsIgde: public cActionBase{
public:
	typedef deTObjectReference<cActionSettingsIgde> Ref;
	
	explicit cActionSettingsIgde(igdeWindowMain &window) : cActionBase(window,
		"@Igde.MainWindow.Action.SettingsIgde", window.GetIconSettingsTexPropList(),
		"@Igde.MainWindow.Action.SettingsIgde.ToolTip", deInputEvent::ekcI){}
	
	void OnAction() override{
		igdeDialogSettings::Ref::New(pWindow)->Run(&pWindow);
	}
};


class cActionSettingsTexPropList : public cActionBase{
public:
	typedef deTObjectReference<cActionSettingsTexPropList> Ref;
	
	explicit cActionSettingsTexPropList(igdeWindowMain &window) : cActionBase(window,
		"@Igde.MainWindow.Action.SettingsTexPropList", window.GetIconSettingsTexPropList(),
		"@Igde.MainWindow.Action.SettingsTexPropList.ToolTip", deInputEvent::ekcT){}
	
	void OnAction() override{
		igdeDialogTexturePropertyList::Ref::New(pWindow.GetEnvironment())->Run(&pWindow);
	}
};


class cActionSettingsLogging : public cActionBase{
public:
	typedef deTObjectReference<cActionSettingsLogging> Ref;
	
	explicit cActionSettingsLogging(igdeWindowMain &window) : cActionBase(window,
		"@Igde.MainWindow.Action.SettingsLogging", window.GetIconSettingsEngine(),
		"@Igde.MainWindow.Action.SettingsLogging.ToolTip", deInputEvent::ekcL){}
	
	void OnAction() override{
		pWindow.ShowWindowLogger();
	}
};


class cActionWindowEditor : public cActionBase{
private:
	igdeEditorModuleDefinition &pModule;
	
	static decString BuildDescription(igdeWindowMain &window, const igdeEditorModuleDefinition &module){
		decString text;
		text.FormatSafe(window.GetEnvironment().GetTranslationManager().
			Translate("Igde.MainWindow.Action.WindowEditor.Description").ToUTF8(), module.GetName());
		return text;
	}
	
public:
	typedef deTObjectReference<cActionWindowEditor> Ref;
	
	cActionWindowEditor(igdeWindowMain &window, igdeEditorModuleDefinition &module, bool smallIcon = true) :
	cActionBase(window, module.GetName(), nullptr, BuildDescription(window, module)),
	pModule(module){
		igdeIcon::Ref icon;
		const decString &path = smallIcon || module.GetIconLarge().IsEmpty() ? module.GetIconSmall() : module.GetIconLarge();
		if(!path.IsEmpty()){
			try{
				icon = igdeIcon::LoadPNG(*module.GetModule(), path);
			}catch(const deException &e){
				icon = nullptr;
				window.GetEnvironment().GetLogger()->LogException(LOGSOURCE, e);
			}
		}
		if(!icon){
			icon = window.GetStockIcon(igdeEnvironment::esiWarning);
		}
		SetIcon(icon);
	}
	
	void OnAction() override{
		pWindow.GetModuleManager().SetActiveModule(&pModule);
	}
	
	void Update() override{
		SetSelected(&pModule == pWindow.GetModuleManager().GetActiveModule());
	}
};


class cTimerFrameUpdate : public igdeTimer{
	igdeWindowMain &pWindow;
	
public:
	typedef deTObjectReference<cTimerFrameUpdate> Ref;
	
	explicit cTimerFrameUpdate(igdeWindowMain &window) :
	igdeTimer(window.GetEnvironment()), pWindow(window){}
	
	virtual void OnTimeout(){
		pWindow.OnFrameUpdate();
	}
};

class cTimerSyncProject : public igdeTimer{
	igdeWindowMain &pWindow;
	
public:
	typedef deTObjectReference<cTimerSyncProject> Ref;
	
	explicit cTimerSyncProject(igdeWindowMain &window) :
	igdeTimer(window.GetEnvironment()), pWindow(window){}
	
	virtual void OnTimeout(){
		pWindow.UpdateSyncProject();
	}
};



// Class igdeWindowMain
/////////////////////////

// Constructor, destructor
////////////////////////////

igdeWindowMain::igdeWindowMain(igdeEnvironmentIGDE &environment) :
igdeMainWindow(environment, "@Igde.MainWindow.Title"),

pEnvironmentIGDE(environment),

pConfiguration(*this),
pConfigurationLocal(*this),
pModuleManager(nullptr),
pLoadSaveSystem(nullptr),
pGDPreviewManager(nullptr),
pSharedFontList(nullptr),
pResourceLoader(nullptr),
pUIHelper(nullptr),
pUIHelperProperties(nullptr),

pStatusBar(nullptr),
pSBProgress(nullptr),

pElapsedTime(0.0f),
pMinUpdateTime(0.01f), //0.0f;//0.00001f;
pTimer(nullptr),

pDisplayFPSInfo(false),
pFPSAccum(0),
pFPSFrames(0),
pFPSRate(1),

pPauseUpdating(false),
pFirstEngineRun(true)
{
	pEnvironmentIGDE.SetWindowMain(this);
	
	SetSize(igdeApplication::app().DisplayScaled(decPoint(1600, 900)));
	
	try{
		pConfiguration.LocatePath();
		
		pVFS = deVirtualFileSystem::Ref::New();
		pConfiguration.InitVirtualFileSystem();
		
		pInitLogger(); // log file depends on VFS to be ready
		
		pConfiguration.LogImportantValues();
		
		pTranslationManager = deTUniqueReference<igdeTranslationManager>::New(pEnvironmentIGDE);
		pTranslationManager->LoadIgdeLanguagePacks(decPath::CreatePathUnix("/data/languages"));
		pConfiguration.SetLanguage(pTranslationManager->GetActiveLanguage());
		
		pUIHelper = new igdeUIHelper(pEnvironmentIGDE);
		pUIHelperProperties = new igdeUIHelper(*pUIHelper);
		
		pSharedFontList = new igdeSharedFontList(pEnvironmentIGDE);
		pTimer = new decTimer;
		
		pResourceLoader = new igdeResourceLoader(pEnvironmentIGDE);
		
		pClipboard = deTUniqueReference<igdeClipboard>::New();
		
		CreateEngineController(); // uses methods provided by base class
		GetEngineController().UpdateEngine(nullptr, pConfiguration.GetPathIGDEData(),
			pConfiguration.GetPathIGDEEditorData());
		
		pCreateSharedModelCollisionRig();
		pLoadStockSkins();
		pLoadStockModels();
		pLoadStockRigs();
		
		pAddIGDEEngineModules();
		GetEngineController().ActivateModule(igdeEngineController::esScripting, "IGDEScript");
		
		pLoadSaveSystem = new igdeLoadSaveSystem(this);
		pLoadSaveSystem->UpdatePatternLists();
		
		pGDPreviewManager = new igdeGDPreviewManager(pEnvironmentIGDE);
		pGDPreviewManager->SetDirectoryObjectClass("objectclass");
		pGDPreviewManager->SetDirectorySkin("skin");
		pGDPreviewManager->SetDirectorySky("sky");
		
		pLoadTexturePropertyList();
		
		pConfiguration.LoadConfiguration();
		/*
		if(pConfiguration.GetGameDefinitionManager()->GetDefinitionCount() == 0){
			igdeGameDefinition::Ref gamedef = CreateNewGameDefinition();
			pConfiguration.GetGameDefinitionManager()->AddDefinition(gamedef);
			gamedef = nullptr;
			
// 			igdeCommonDialogs::Error( this, "Error", "No Game Definitions found!" );
// 			DETHROW( deeInvalidParam );
		}
		*/
// 		GetEngineController().UpdateEngine( pConfiguration.GetGameDefinitionManager()->GetDefinitionAt( 0 ) );
		
		// load the igde game definition
		
		pLoadIGDEGameDefinition();
		
		pLoadSharedGameDefinitions();
		
		pLoadTemplates();
		
		pIconApplication = igdeIcon::LoadPNG(pEnvironmentIGDE, "data/icons/application.png");
		SetIcon(pIconApplication);
		
		pIconGameNew = igdeIcon::LoadPNG(pEnvironmentIGDE, "data/icons/game_new.png");
		pIconGameOpen = igdeIcon::LoadPNG(pEnvironmentIGDE, "data/icons/game_open.png");
		pIconGameSave = igdeIcon::LoadPNG(pEnvironmentIGDE, "data/icons/game_save.png");
		pIconGameSaveAs = igdeIcon::LoadPNG(pEnvironmentIGDE, "data/icons/game_saveas.png");
		pIconGameExit = igdeIcon::LoadPNG(pEnvironmentIGDE, "data/icons/game_exit.png");
		pIconGameReloadXMLElementClasses = igdeIcon::LoadPNG(pEnvironmentIGDE, "data/icons/settings_engine.png");
		pIconSettingsIGDE = igdeIcon::LoadPNG(pEnvironmentIGDE, "data/icons/settings_igde.png");
		pIconSettingsEngine = igdeIcon::LoadPNG(pEnvironmentIGDE, "data/icons/settings_engine.png");
		pIconSettingsTexPropList = igdeIcon::LoadPNG(pEnvironmentIGDE, "data/icons/settings_engine.png");
		
		pLoadStockIcons();
		pCreateGuiThemes();
		
		pModuleManager = new igdeEditorModuleManager(*this);
		ChangeLanguage(pConfiguration.GetLanguage()); // requires modules to be loaded
		
		pCreateActions();
		pCreateMenu();
		
		
		// create window content
		igdeContainerBorder::Ref content(igdeContainerBorder::Ref::New(pEnvironmentIGDE));
		AddChild(content);
		
		
		// top side
		igdeContainerFlow::Ref panel(igdeContainerFlow::Ref::New(
			pEnvironmentIGDE, igdeContainerFlow::eaY));
		content->AddChild(panel, igdeContainerBorder::eaTop);
		
		pMenuBar = igdeMenuBar::Ref::New(pEnvironmentIGDE);
		panel->AddChild(pMenuBar);
		
		pToolBarDockTop = igdeToolBarDock::Ref::New(pEnvironmentIGDE, igdeToolBarDock::esTop);
		panel->AddChild(pToolBarDockTop);
		
		
		// bottom side
		panel = igdeContainerFlow::Ref::New(pEnvironmentIGDE, igdeContainerFlow::eaY);
		content->AddChild(panel, igdeContainerBorder::eaBottom);
		
		pToolBarDockBottom = igdeToolBarDock::Ref::New(pEnvironmentIGDE, igdeToolBarDock::esBottom);
		panel->AddChild(pToolBarDockBottom);
		
		pStatusBar = igdeStatusBar::Ref::New(environment);
		pStatusBar->SetText("@Igde.MainWindow.StatusReady");
		panel->AddChild(pStatusBar);
		
		pUIHelper->ProgressBar(pStatusBar, "", 0, 100, true, pSBProgress);
		pSBProgress->SetVisible(false);
		
		
		// left side
		panel = igdeContainerFlow::Ref::New(pEnvironmentIGDE, igdeContainerFlow::eaX);
		content->AddChild(panel, igdeContainerBorder::eaLeft);
		
		pToolBarDockLeft = igdeToolBarDock::Ref::New(pEnvironmentIGDE, igdeToolBarDock::esLeft);
		panel->AddChild(pToolBarDockLeft);
		
		
		// right side
		panel = igdeContainerFlow::Ref::New(pEnvironmentIGDE, igdeContainerFlow::eaX);
		content->AddChild(panel, igdeContainerBorder::eaRight);
		
		pFraEditors = igdeContainerFlow::Ref::New(pEnvironmentIGDE, igdeContainerFlow::eaY);
		panel->AddChild(pFraEditors);
		
		pToolBarDockRight = igdeToolBarDock::Ref::New(pEnvironmentIGDE, igdeToolBarDock::esRight);
		panel->AddChild(pToolBarDockRight);
		
		
		// center
		auto splitted = igdeContainerSplitted::Ref::New(pEnvironmentIGDE,
			igdeContainerSplitted::espRight, igdeApplication::app().DisplayScaled(400));
		content->AddChild(splitted, igdeContainerBorder::eaCenter);
		
		// pWPMetaContextList = igdeWPMetaContextList::Ref::New(pEnvironmentIGDE);
		// splitted->AddChild(pWPMetaContextList, igdeContainerSplitted::eaSide);
		
		pSwiContent = igdeSwitcher::Ref::New(pEnvironmentIGDE);
		
		igdeContainerBorder::Ref emptyContainer(igdeContainerBorder::Ref::New(pEnvironmentIGDE));
		pSwiContent->AddChild(emptyContainer);
		
		splitted->AddChild(pSwiContent, igdeContainerSplitted::eaCenter);
		
		
		// fill it
		pCreateToolBarGame();
// 		pTBEditors = igdeToolBar::Ref::New(pEnvironmentIGDE);
		
		CreatePlaceholderGameProject();
		
	}catch(const deException &){
		pCleanUp();
		throw;
	}
}

igdeWindowMain::~igdeWindowMain(){
}



// Management
///////////////

void igdeWindowMain::ShowWindowLogger(){
	if(!pWindowLogger){
		pWindowLogger = igdeWindowLogger::Ref::New(pEnvironmentIGDE);
		pWindowLogger->SetHistoryLogger(GetLoggerHistory());
	}
	
	pWindowLogger->SetVisible(true);
	pWindowLogger->RaiseAndActivate();
}



bool igdeWindowMain::ProcessCommandLine(const decUnicodeStringList &arguments){
	decUnicodeStringList args(arguments);
	decString loadFile;
	
	while(args.GetCount() > 0){
		const decString arg(args.GetAt(0).ToUTF8());
		args.RemoveFrom(0);
		
		if(arg == "--showFPS"){
			pDisplayFPSInfo = true;
			
		}else if(arg.BeginsWith("--") || arg.BeginsWith("-")){
			decString message;
			message.Format("Unknown argument '%s'", arg.GetString());
			DETHROW_INFO(deeInvalidParam, message);
			
		}else if(loadFile.IsEmpty()){
			loadFile = arg;
			break;
		}
	}
	
	if(loadFile.IsEmpty()){
		#ifdef IGDE_NULL_TOOLKIT
		printf("deigde <project-file.degp> {--help | ...}\n");
		DETHROW_INFO(deeInvalidParam, "Missing arguments");
		#endif
		
		return igdeDialogStartUp::Ref::New(*this)->Run(this);
	}
	
	GetLogger()->LogInfoFormat(LOGSOURCE, "Loading game project %s", loadFile.GetString());
	
	auto pathLoadFile = decPath::CreatePathNative(loadFile);
	if(!pathLoadFile.IsAbsolute()){
		pathLoadFile = pathLoadFile.AbsolutePath(decPath::CreateWorkingDirectory());
		loadFile = pathLoadFile.GetPathNative();
	}
	
	if(!LoadGameProject(loadFile)){
		return false;
	}
	
	pAfterLoadArguments = args;
	
	#ifdef IGDE_NULL_TOOLKIT
	if(pAfterLoadArguments.GetCount() == 0){
		printf("deigde <project-file.degp> {--help | ...}\n");
		DETHROW_INFO(deeInvalidParam, "Missing arguments");
	}
	#endif
	return true;
}



void igdeWindowMain::SetGameProject(igdeGameProject *project){
	if(project == pGameProject){
		return;
	}
	
	const igdeGameProject::Ref oldProject(pGameProject);
	
	pGameProject = project;
	GetEngineController().UpdateEngine(project, pConfiguration.GetPathIGDEData(),
		pConfiguration.GetPathIGDEEditorData());
	
	if(project){
		project->GetGameDefinition()->UpdateEngineObjects();
	}
	
	pModuleManager->GetModules().Visit([&](igdeEditorModuleDefinition &md){
		if(md.IsModuleRunning()){
			md.GetModule()->OnGameProjectChanged();
		}
	});
	
	pEnvironmentListeners.Visit([&](igdeEnvironmentListener &l){
		l.OnGameProjectChanged();
	});
	
	// update window title
	const decPath path(decPath::CreatePathNative(project->GetFilePath()));
	decString title;
	
	if(path.GetComponentCount() == 0){
		title = "@Igde.MainWindow.Title";
		
	}else{
		title.Format("%s - %s", GetEnvironment().GetTranslationManager().
			Translate("Igde.MainWindow.Title").ToUTF8().GetString(),
			path.GetLastComponent().GetString());
	}
	
	SetTitle(title);
	
	// load configuration
	pConfigurationLocal.LoadConfiguration();
	pModuleManager->ActivateMostRecentModule();
}

bool igdeWindowMain::CreateNewGameProject(){
	igdeDialogNewGameProject::Ref dialog(igdeDialogNewGameProject::Ref::New(*this));
	if(dialog->Run(this)){
		SetGameProject(dialog->GetNewProject());
		pModuleManager->ActivateProjectManager();
		return true;
	}
	return false;
}

void igdeWindowMain::CreatePlaceholderGameProject(){
	const igdeGameProject::Ref project(igdeGameProject::Ref::New(pEnvironmentIGDE));
	project->SetProjectGameDefinition(CreateNewGameDefinition());
	project->MergeGameDefinitions();
	SetGameProject(project);
	
	pModuleManager->ActivateProjectManager();
}

void igdeWindowMain::InitGameProject(igdeGameProject &project){
	pLoadXMLElementClasses(project);
	pFindAndAddSkins(project);
	pFindAndAddSkies(project);
	project.MergeGameDefinitions();
}

bool igdeWindowMain::LoadGameProject(const char *filename){
	GetLogger()->LogInfoFormat(LOGSOURCE, "Open game project %s", filename);
	
	try{
		const igdeGameProject::Ref project(pLoadSaveSystem->LoadGameProject(filename));
		
		pLoadXMLElementClasses(project);
		pFindAndAddSkins(project);
		pFindAndAddSkies(project);
		project->MergeGameDefinitions();
		
		SetGameProject(project);
		
		AddRecentGameProject(filename);
		return true;
		
	}catch(const deException &e){
		GetLogger()->LogException(LOGSOURCE, e);
		igdeCommonDialogs::ErrorFormat(*this, "@Igde.MainWindow.DialogOpenProject.Title",
			"@Igde.MainWindow.ErrorLoadFailed", e.GetDescription().GetString());
		
		const int index = pConfiguration.GetRecentProjectList().IndexOf(filename);
		if(index != -1){
			if(igdeCommonDialogs::Question(*this, igdeCommonDialogs::ebsYesNo, "@Igde.MainWindow.DialogOpenProject.Title",
			"@Igde.MainWindow.RemoveRecentConfirm") == igdeCommonDialogs::ebYes){
				pConfiguration.GetRecentProjectList().RemoveFrom(index);
				pConfiguration.SaveConfiguration();
				UpdateRecentProjectMenu();
			}
		}
		
		return false;
	}
}

void igdeWindowMain::SaveGameProject(const char *filename){
	GetLogger()->LogInfoFormat(LOGSOURCE, "Saving game project %s", filename);
	pLoadSaveSystem->SaveGameProject(pGameProject, filename);
	
	pGameProject->SetFilePath(filename);
	pGameProject->SetChanged(false);
	
	AddRecentGameProject(filename);
}

void igdeWindowMain::AddRecentGameProject(const char *filename){
	// add to recent project list
	decStringList &recentProjectList = pConfiguration.GetRecentProjectList();
	const int recentProjectIndex = recentProjectList.IndexOf(filename);
	
	if(recentProjectIndex == -1){
		recentProjectList.Insert(filename, 0);
		
		while(recentProjectList.GetCount() > pConfiguration.GetMaxRecentProjectEntries()){
			recentProjectList.RemoveFrom(recentProjectList.GetCount() - 1);
		}
		
	}else{
		recentProjectList.Move(recentProjectIndex, 0);
	}
	pConfiguration.SaveConfiguration();
	
	// update menu
	UpdateRecentProjectMenu();
}



igdeGameDefinition::Ref igdeWindowMain::CreateNewGameDefinition(){
	decPath pathGameDef(decPath::CreatePathNative(pConfiguration.GetPathShares()));
	pathGameDef.AddComponent("newproject.degd");
	
	const igdeGameDefinition::Ref gamedef(igdeGameDefinition::Ref::New(pEnvironmentIGDE));
	gamedef->SetFilename(pathGameDef.GetPathNative());
	
	decPath pathProjectDir(decPath::CreatePathNative(pConfiguration.GetPathProjects()));
	pathProjectDir.AddComponent(Translate("Igde.NewGameProject.DefaultProjectDir").ToUTF8());
	gamedef->SetBasePath(pathProjectDir.GetPathNative());
	
	igdeXMLGameDefinition(pEnvironmentIGDE, GetLogger()).Load(
		decDiskFileReader::Ref::New(pathGameDef.GetPathNative()), gamedef);
	
	return gamedef;
}



void igdeWindowMain::DisplayException(const deException &exception){
	GetLogger()->LogException(LOGSOURCE, exception);
	igdeCommonDialogs::Exception(*this, exception);
}

void igdeWindowMain::ActiveModuleSharedMenusChanged(){
	RebuildMenu();
}

void igdeWindowMain::ActiveModuleSharedToolBarsChanged(){
	RebuildToolBars();
}

void igdeWindowMain::MetaContextsChanged(){
	pUpdateWPContextList();
}

void igdeWindowMain::ActivateEditor(igdeEditorModule *editor){
	DEASSERT_NOTNULL(editor)
	
	igdeEditorModuleDefinition * const md = pModuleManager->GetModules().FindOrDefault([&](const igdeEditorModuleDefinition &m){
		return m.GetModule() == editor;
	});
	if(md){
		pModuleManager->SetActiveModule(md);
	}
}



void igdeWindowMain::RebuildMenu(){
	if(!pMenuBar){
		return;
	}
	
	// clear the menu bar from all entries
	pMenuBar->RemoveAllChildren();
	
	// add menus
	pMenuBar->AddChild(pMenuGame);
	
	igdeEditorWindow * editorWindow = nullptr;
	igdeEditorModuleDefinition * const editorModuleDef = pModuleManager->GetActiveModule();
	if(editorModuleDef){
		igdeEditorModule * const editorModule = editorModuleDef->GetModule();
		if(editorModule){
			editorWindow = editorModule->GetEditorWindow();
		}
	}
	
	if(editorWindow){
		editorWindow->GetSharedMenus().Visit([&](igdeMenuCascade *m){
			pMenuBar->AddChild(m);
		});
	}
	
	pMenuBar->AddChild(pMenuSettings);
	pMenuBar->AddChild(pMenuWindow);
	
	// update
	RebuildWindowMenu();
	UpdateRecentProjectMenu();
}

void igdeWindowMain::RebuildToolBars(){
	if(!pToolBarDockTop || !pToolBarDockLeft || !pToolBarDockRight || !pToolBarDockBottom){
		return;
	}
	
	// remove all toolbars
	pToolBarDockTop->RemoveAllChildren();
	pToolBarDockLeft->RemoveAllChildren();
	pToolBarDockRight->RemoveAllChildren();
	pToolBarDockBottom->RemoveAllChildren();
	
	// add our toolbars
	pToolBarDockTop->AddChild(pTBGame);
// 	pToolBarDockRight->AddChild( pTBEditors );
	
	// add active editor module toolbars
	igdeEditorWindow * editorWindow = nullptr;
	igdeEditorModuleDefinition * const editorModuleDef = pModuleManager->GetActiveModule();
	if(editorModuleDef){
		igdeEditorModule * const editorModule = editorModuleDef->GetModule();
		if(editorModule){
			editorWindow = editorModule->GetEditorWindow();
		}
	}
	
	if(editorWindow){
		editorWindow->GetSharedToolBars().Visit([&](igdeToolBar *tb){
			// TODO add it to the desired dock
			pToolBarDockTop->AddChild(tb);
		});
	}
}

void igdeWindowMain::SwitchToModuleWindow(){
	if(!pModuleManager->GetActiveModule()
	|| !pModuleManager->GetActiveModule()->GetModule() 
	|| !pModuleManager->GetActiveModule()->GetModule()->GetEditorWindow()){
		pSwiContent->SetCurrent(0); // empty container
		return;
	}
	
	const int index = pSwiContent->GetChildren().IndexOf(
		pModuleManager->GetActiveModule()->GetModule()->GetEditorWindow());
	if(index != -1){
		pSwiContent->SetCurrent(index);
	}
	
	pUpdateWPContextList();
}

void igdeWindowMain::RebuildWindowMenu(){
	if(pMenuWindow){
		pUpdateMenuWindow(pMenuWindow);
	}
}

void igdeWindowMain::UpdateRecentProjectMenu(){
	if(pMenuRecentProjects){
		pUpdateMenuRecentProjects(pMenuRecentProjects);
	}
}

bool igdeWindowMain::IsSyncGameDefTaskRunning() const{
	return pTaskSyncGameDefinition.IsNotNull();
}



void igdeWindowMain::ReloadXMLElementClasses(){
	if(!pGameProject){
		return;
	}
	
	try{
		pLoadXMLElementClasses(*pGameProject);
		
	}catch(const deException &e){
		GetLogger()->LogException(LOGSOURCE, e);
		DisplayException(e);
	}
	
	pTaskSyncGameDefinition = igdeTaskSyncGameDefinition::Ref::New(*this);
	pTaskSyncGameDefinition->SetReloadXMLElementClasses(true);
	
	if(!pTimerSyncProject){
		pTimerSyncProject = cTimerSyncProject::Ref::New(*this);
		pTimerSyncProject->Start(10, true);
	}
	
	pActionGameReloadXMLElementClasses->Update();
}

void igdeWindowMain::ReFindAndAddSkins(){
	if(!pGameProject){
		return;
	}
	
	try{
		pFindAndAddSkins(*pGameProject);
		pGameProject->MergeGameDefinitions();
		
	}catch(const deException &e){
		GetLogger()->LogException(LOGSOURCE, e);
		DisplayException(e);
	}
}

void igdeWindowMain::ReFindAndAddSkies(){
	if(!pGameProject){
		return;
	}
	
	try{
		pFindAndAddSkies(*pGameProject);
		pGameProject->MergeGameDefinitions();
		
	}catch(const deException &e){
		GetLogger()->LogException(LOGSOURCE, e);
		DisplayException(e);
	}
}

void igdeWindowMain::ChangeLanguage(const decString &language){
	// change language in the translation manager. this replaces the active language packs
	// with all base IGDE language packs matching the selected language
	pTranslationManager->SetActiveLanguage(language);
	
	if(language != igdeTranslationManager::FallbackLanguage){
		// add english language pack from all active modules as fallback for missing translations
		pModuleManager->GetModules().Visit([&](igdeEditorModuleDefinition &md){
			if(md.IsModuleRunning()){
				auto found = md.GetModule()->GetLanguagePacks().FindByLanguage(igdeTranslationManager::FallbackLanguage);
				if(found){
					pTranslationManager->AddActiveLanguagePack(found);
				}
			}
		});
	}
	
	// add language packs from all active modules matching the selected language
	pModuleManager->GetModules().Visit([&](igdeEditorModuleDefinition &md){
		if(md.IsModuleRunning()){
			auto found = md.GetModule()->GetLanguagePacks().FindByLanguage(language);
			if(found){
				pTranslationManager->AddActiveLanguagePack(found);
			}
		}
	});
	
	// save the new language in the configuration and save to disk
	pConfiguration.SetLanguage(language);
	pConfiguration.SaveConfiguration();
	
	// update all UI elements potentially affected by the new language
	OnLanguageChanged();
	
	pModuleManager->GetModules().Visit([&](igdeEditorModuleDefinition &md){
		if(md.IsModuleRunning()){
			md.GetModule()->OnLanguageChanged();
		}
	});
	
	RebuildMenu();
	RebuildToolBars();
}


void igdeWindowMain::SetProgressVisible(bool visible){
	pSBProgress->SetVisible(visible);
}

void igdeWindowMain::SetProgress(float progress){
	pSBProgress->SetValue((int)(progress * 100.0f + 0.5f));
}

void igdeWindowMain::SetProgressText(const char *text){
	pStatusBar->SetText(text);
}



void igdeWindowMain::SetMinUpdateTime(float seconds){
	pMinUpdateTime = decMath::max(seconds, 0.0f);
}



void igdeWindowMain::OnBeforeEngineStart(){
	pModuleManager->GetModules().Visit([&](igdeEditorModuleDefinition &md){
		if(md.IsModuleRunning()){
			md.GetModule()->OnBeforeEngineStart();
		}
	});
	
	pEnvironmentListeners.Visit([&](igdeEnvironmentListener &l){
		l.OnBeforeEngineStart();
	});
}

void igdeWindowMain::OnAfterEngineStart(){
	pLoadSaveSystem->UpdatePatternLists();
	pGDPreviewManager->OnAfterEngineStart();
	
	pModuleManager->GetModules().Visit([&](igdeEditorModuleDefinition &md){
		if(md.IsModuleRunning()){
			md.GetModule()->OnAfterEngineStart();
		}
	});
	
	// first time init. we have to move this here since this is the only safe time to
	// start anything potentially requiring the game engine object to be present.
	if(!pFirstEngineRun){
		return;
	}
	pFirstEngineRun = false;
	
	// start modules now the engine is running and we are constructed
	pModuleManager->StartModules();
	
	if(!pModuleManager->GetActiveModule()){
		RebuildMenu();
	}
	
	pRebuildToolBarEditors();
	RebuildWindowMenu();
	RebuildToolBars();
	
	// reset timer
	pTimer->Reset();
	
	pEnvironmentListeners.Visit([&](igdeEnvironmentListener &l){
		l.OnAfterEngineStart();
	});
}

void igdeWindowMain::OnBeforeEngineStop(){
	pEnvironmentListeners.Visit([&](igdeEnvironmentListener &l){
		l.OnBeforeEngineStop();
	});
	
	pGDPreviewManager->OnBeforeEngineStop();
	
	pModuleManager->GetModules().Visit([&](igdeEditorModuleDefinition &md){
		if(md.IsModuleRunning()){
			md.GetModule()->OnBeforeEngineStop();
		}
	});
}

void igdeWindowMain::OnAfterEngineStop(){
	pEnvironmentListeners.Visit([&](igdeEnvironmentListener &l){
		l.OnAfterEngineStop();
	});
	
	pModuleManager->GetModules().Visit([&](igdeEditorModuleDefinition &md){
		if(md.IsModuleRunning()){
			md.GetModule()->OnAfterEngineStop();
		}
	});
}



bool igdeWindowMain::QuitRequest(){
	// RequestSaveDocuments returns true if user wants to continue closing the application.
	// this can mean to save the documents first or to not save them first.
	return RequestSaveDocuments("@Igde.MainWindow.RequestSave.Quit", nullptr);
}



void igdeWindowMain::OnFrameUpdate(){
	if(pPauseUpdating){
		// stop the busy event loop until an event arrives. we just want to stop consuming
		// CPU time if the window is minimized or otherwise put out of sight in a way the
		// user obviously does not want to work with it right now.
// 		getApp()->runOneEvent();
		return;
	}
	if(!pTimer){
		return;  // cleaning up can still call timer
	}
	
	pElapsedTime += pTimer->GetElapsedTime();
	
	// to avoid spamming FOX the update speed is limited. this limit can be
	// modified using an option. Useful to be increased only for speed testing.
	bool doUpdate = false;
	
	if(GetEngineController().GetRunning()){
		if(pElapsedTime >= pMinUpdateTime){
			doUpdate = true;
		}
		
	}else{
		doUpdate = false; // no updates if the engine is stopped
		pElapsedTime = 0.0f;
		pFPSAccum = 0.0f;
		pFPSFrames = 1;
		pFPSRate = 0;
	}
	
	if(!doUpdate){
		return;
	}
	
	// clamp update time to a maximum of 0.2 seconds. this avoids jumps in case the event processing
	// gets a bit chocked up in FOX for a short time. this equals to a lower limit of 5Hz. if
	// somebody really ends up with 5Hz or less permanently he should adjust the module parameters
	// anyways to get a reasonable working environment
	pElapsedTime = decMath::min(pElapsedTime, 0.2f);
	
	// update fps tracker
	//printf( "update elapsed %i\n", (int)(pElapsedTime*1e6f) );
	pFPSAccum += pElapsedTime;
	pFPSFrames++;
	if(pFPSAccum >= 1.0f){
		pFPSRate = pFPSFrames;
		pFPSFrames = 0;
		pFPSAccum -= (int)pFPSAccum;
		
		if(pDisplayFPSInfo){
			//pLogger->LogInfoFormat( LOGGING_NAME, "Average FPS over the last second: %i frames, %ims frame time.", pFPSRate, 1000 / pFPSRate );
			printf("Average FPS: %i frames, %ims frame time.\n", pFPSRate, 1000 / pFPSRate);
		}
	}
	
	// update engine
	deEngine &engine = *GetEngine();
	
	// input is not processed as this would interfere with FOX event handling
	
	// set the elapsed time. we use our own elapsed time to make sure engine
	// and igde module processing is synchronous
	engine.SetElapsedTime(pElapsedTime);
	pElapsedTime = 0.0f;
	
	// run a single frame update. through our own igde script module we get UpdateFrame
	// called which does the actual frame update jobs
	try{
		engine.RunSingleFrame();
		
	}catch(const deException &exception){
		DisplayException(exception);
		engine.SignalSystemFailed();
	}
	
	// check for errors. if something went wrong shut down the engine
	if(engine.GetScriptFailed() || engine.GetSystemFailed()){
		engine.GetErrorTrace()->AddPoint(nullptr, "igdeWindowMain::OnFrameUpdate", __LINE__);
		StopEngine();
	}
	
	// process after start command line if present
	if(pModuleManager->GetModules().IsNotEmpty() && pAfterLoadArguments.IsNotEmpty()){
		try{
			while(pAfterLoadArguments.IsNotEmpty()){
				const int argCount = pAfterLoadArguments.GetCount();
				
				if(pModuleManager->GetModules().HasMatching([&](const igdeEditorModuleDefinition &md){
					igdeEditorModule * const module = md.GetModule();
					if(module && !module->ProcessCommandLine(pAfterLoadArguments)){
						pAfterLoadArguments.RemoveAll();
						pEnvironmentIGDE.CloseApplication();
						return true;
					}
					return false;
				})){
					return;
				}
				
				if(pAfterLoadArguments.GetCount() == argCount){
					if(pAfterLoadArguments.GetAt(0).ToUTF8() == "--help"){
						pAfterLoadArguments.RemoveAll();
						pEnvironmentIGDE.CloseApplication();
						return;
					}
					
					decString message;
					message.Format("Unknown argument '%s'", pAfterLoadArguments.GetAt(0).ToUTF8().GetString());
					DETHROW_INFO(deeInvalidParam, message);
				}
			}
			
		}catch(const deException &e){
			pAfterLoadArguments.RemoveAll();
			#ifdef IGDE_NULL_TOOLKIT
			throw e;
			#else
			DisplayException(e);
			pEnvironmentIGDE.CloseApplication();
			return;
			#endif
		}
		
		#ifdef IGDE_NULL_TOOLKIT
		printf("deigde <project-file.degp> {--help | ...}\n");
		DETHROW_INFO(deeInvalidParam, "Missing Arguments");
		#endif
	}
}

void igdeWindowMain::OnProjectGameDefinitionChanged(){
	pTaskSyncGameDefinition = igdeTaskSyncGameDefinition::Ref::New(*this);
	
	if(!pTimerSyncProject){
		pTimerSyncProject = cTimerSyncProject::Ref::New(*this);
		pTimerSyncProject->Start(10, true);
	}
	
	pActionGameReloadXMLElementClasses->Update();
	
	pEnvironmentListeners.Visit([&](igdeEnvironmentListener &l){
		l.OnProjectGameDefinitionChanged();
	});
}

void igdeWindowMain::ArmUpdateTimer(){
	if(!pTimerFrameUpdate){
		pTimerFrameUpdate = cTimerFrameUpdate::Ref::New(*this);
		pTimerFrameUpdate->Start(1, true); // 5
	}
}

void igdeWindowMain::UpdateFrame(){
	const float elapsed = GetEngine()->GetElapsedTime();
	
	pResourceLoader->Update();
	pGDPreviewManager->Update();
	
	// update modules
	pModuleManager->GetModules().Visit([&](igdeEditorModuleDefinition &md){
		if(!md.IsModuleRunning()){
			return;
		}
		
		igdeEditorModule * const module = md.GetModule();
		if(!module){
			return;
		}
		
		module->OnFrameUpdate(elapsed);
	});
	
	pEnvironmentListeners.Visit([&](igdeEnvironmentListener &l){
		l.OnFrameUpdate(elapsed);
	});
	
	// update logging window
	if(pWindowLogger){
		pWindowLogger->OnFrameUpdate();
	}
}

void igdeWindowMain::UpdateSyncProject(){
	if(!pTaskSyncGameDefinition){
		if(pTimerSyncProject){
			pTimerSyncProject->Stop();
			pTimerSyncProject = nullptr;
		}
		return;
	}
	
	try{
		if(pTaskSyncGameDefinition->Step()){
			return;
		}
		
		if(pTimerSyncProject){
			pTimerSyncProject->Stop();
			pTimerSyncProject = nullptr;
		}
		
		pTaskSyncGameDefinition = nullptr;
		pActionGameReloadXMLElementClasses->Update();
		
	}catch(const deException &e){
		if(pTimerSyncProject){
			pTimerSyncProject->Stop();
			pTimerSyncProject = nullptr;
		}
		if(pTaskSyncGameDefinition){
			pTaskSyncGameDefinition = nullptr;
		}
		
		DisplayException(e);
		pActionGameReloadXMLElementClasses->Update();
	}
}



bool igdeWindowMain::RequestSaveDocuments(const char *title, const char *message){
	decStringList changedDocuments;
	
	pModuleManager->GetModules().Visit([&](igdeEditorModuleDefinition &md){
		if(!md.IsModuleRunning()){
			return;
		}
		
		decStringList mcdList;
		md.GetModule()->GetChangedDocuments(mcdList);
		
		mcdList.Visit([&](const decString &filename){
			changedDocuments.Add(md.GetID() + ": " + filename);
		});
	});
	
	// ask the user which documents to save:
	// 
	// TODO create an own dialog for this containing an icon list. for each entry show the
	//      filename with the editor icon left to it. store the save information as a struct
	//      with module pointer and filename assigned as data pointer. this avoids this
	//      stupid split-string hack used below which can only break sooner or later
	
	if(changedDocuments.IsNotEmpty()){
		/*
		igdeCommonDialogs needs a ChoiceString in addition to SelectString allowing to select
		more then one string from a list of strings returning decTList<int> as result.
		
		const int selection = FXChoiceBox::ask(this, MBOX_OK_CANCEL,
			title, "Changed Documents", nullptr, choices);
		
		if(selection == -1){
			return false;
		}
		*/
		
		decString text;
		
		if(message){
			text = message;
			
		}else{
			text = GetEnvironment().GetTranslationManager().
				Translate("Igde.MainWindow.RequestSave.UnsavedChanges").ToUTF8();
		}
		text += "\n\n";
		
		text += DEJoin(changedDocuments, ", ");
		
		//MBOX_QUIT_SAVE_CANCEL
		switch(igdeCommonDialogs::Question(*this, igdeCommonDialogs::ebsYesNoCancel, title, text)){
		case igdeCommonDialogs::ebNo:
			return true; // do not save and continue
			
		case igdeCommonDialogs::ebCancel:
			return false; // do not save but also do not continue
			
		case igdeCommonDialogs::ebYes:
			break; // do save and continue
			
		default: // should never happen
			return false;
		}
	}
	
	// save documents
	for(const auto &document : changedDocuments){
		const decStringList parts(document.Split(':'));
		
		if(parts.GetCount() != 2){
			igdeCommonDialogs::Error(*this, title, "@Igde.MainWindow.ErrorInternal");
			return false;
		}
		
		const decString moduleID(parts.GetAt(0).GetTrimmed());
		const decString docfile(parts.GetAt(1).GetTrimmed());
		igdeEditorModuleDefinition * const moduleDefinition = pModuleManager->GetModuleWithID(moduleID);
		
		if(!moduleDefinition || !moduleDefinition->IsModuleRunning()
		|| !moduleDefinition->GetModule()->SaveDocument(docfile)){
			igdeCommonDialogs::ErrorFormat(*this, title, "@Igde.MainWindow.ErrorSaveFailed", docfile.GetString());
			return false;
		}
	}
	
	// finished
	return true;
}

igdeIcon *igdeWindowMain::GetStockIcon(igdeEnvironment::eStockIcons icon) const{
	DEASSERT_TRUE(icon >= 0)
	DEASSERT_TRUE(icon < pStockImageCount)
	return pStockIcons[icon];
}

const deSkin::Ref &igdeWindowMain::GetStockSkin(igdeEnvironment::eStockSkins skin) const{
	DEASSERT_TRUE(skin >= 0)
	DEASSERT_TRUE(skin < pStockSkinCount)
	return pStockSkins[skin];
}

const deRig::Ref &igdeWindowMain::GetStockRig(igdeEnvironment::eStockRigs rig) const{
	DEASSERT_TRUE(rig >= 0)
	DEASSERT_TRUE(rig < pStockRigCount)
	return pStockRigs[rig];
}

const deModel::Ref &igdeWindowMain::GetStockModel(igdeEnvironment::eStockModels model) const{
	DEASSERT_TRUE(model >= 0)
	DEASSERT_TRUE(model < pStockModelCount)
	return pStockModels[model];
}



bool igdeWindowMain::CloseWindow(){
	if(!QuitRequest()){
		return false; // do not close window
	}
	
	return true; // close window
}

void igdeWindowMain::OnWindowState(){
	// NOTE listening to minimize/maximize event is not enough since FOX has a bug when
	//      uses on multi-desktop. switching the desktop causes the minimzed window to
	//      get the maximize event send twice although it is still minimized. by checking
	//      the window state directly this problem can be solved
	/*
	if(isMaximized() && !isMinimized()){
		pPauseUpdating = false;
		printf("onMaximized\n");
	}
	*/
	pUpdatePauseUpdating();
}



// IGDE Internal Use Only
///////////////////////////

void igdeWindowMain::CreateNativeWidget(){
	igdeMainWindow::CreateNativeWidget();
}

void igdeWindowMain::DestroyNativeWidget(){
	try{
		pCleanUp();
		
	}catch(const deException &e){
		e.PrintError();
	}
	
	igdeMainWindow::DestroyNativeWidget();
}



// Private Functions
//////////////////////

void igdeWindowMain::pCleanUp(){
	if(pTimerSyncProject){
		pTimerSyncProject->Stop();
		pTimerSyncProject = nullptr;
	}
	if(pTimerFrameUpdate){
		pTimerFrameUpdate->Stop();
		pTimerFrameUpdate = nullptr;
	}
	
	if(pTaskSyncGameDefinition){
		pTaskSyncGameDefinition = nullptr;
	}
	
	// save configuration. we do this first in case something goes wrong
	if(pVFS){
		pConfiguration.SaveConfiguration();
	}
	
	// remove toolbars and menus which could be shared from modules before unloading them
	if(pToolBarDockTop){
		pToolBarDockTop->RemoveAllChildren();
	}
	if(pToolBarDockLeft){
		pToolBarDockLeft->RemoveAllChildren();
	}
	if(pToolBarDockRight){
		pToolBarDockRight->RemoveAllChildren();
	}
	if(pToolBarDockBottom){
		pToolBarDockBottom->RemoveAllChildren();
	}
	if(pMenuBar){
		pMenuBar->RemoveAllChildren();
	}
	if(pMenuWindow){
		pMenuWindow->RemoveAllChildren();
	}
	
	// drop data potentially containing memory allocated by modules
	if(pWPMetaContextList){
		pWPMetaContextList->SetData({});
		pWPMetaContextList->ClearCache();
	}
	if(pClipboard){
		pClipboard->ClearAll();
	}
	
	// shut down all modules. this is faster than shutting down the game engine first
	// and prevents potential problems
	deLogger * const logger = GetLogger();
	if(logger){
		logger->LogInfo(LOGSOURCE, "Shut down editor modules...");
	}
	if(pModuleManager){
		pModuleManager->StopModules();
		pModuleManager->RemoveAllModules();
	}
	if(logger){
		logger->LogInfo(LOGSOURCE, "Shut down editor modules finished");
	}
	
	// shut down game engine
	if(logger){
		logger->LogInfo(LOGSOURCE, "Shut down game engine...");
	}
	StopEngine();
	if(logger){
		logger->LogInfo(LOGSOURCE, "Shut down game engine finished");
	}
	
	// continue cleaning up. now everything can be simply cleaned up
	if(pModuleManager){
		delete pModuleManager;
		pModuleManager = nullptr;
	}
	
	pGameProject = nullptr;
	pIGDEGameDefinition = nullptr;
	
	pSharedGameDefinitions.RemoveAll();
	pTemplates.RemoveAll();
	
	if(pSharedFontList){
		delete pSharedFontList;
		pSharedFontList = nullptr;
	}
	if(pUIHelperProperties){
		delete pUIHelperProperties;
		pUIHelperProperties = nullptr;
	}
	if(pUIHelper){
		delete pUIHelper;
		pUIHelper = nullptr;
	}
	
	if(pGDPreviewManager){
		delete pGDPreviewManager;
		pGDPreviewManager = nullptr;
	}
	if(pLoadSaveSystem){
		delete pLoadSaveSystem;
		pLoadSaveSystem = nullptr;
	}
	if(pResourceLoader){
		delete pResourceLoader;
		pResourceLoader = nullptr;
	}
	
	if(pTimer){
		delete pTimer;
		pTimer = nullptr;
	}
	
	pWindowLogger = nullptr;
	pVFS = nullptr;
}

void igdeWindowMain::pInitLogger(){
	if(!pLoggerHistory){
		pLoggerHistory = igdeLoggerHistory::Ref::New();
		pLoggerHistory->SetHistorySize(250);
	}
	
	const deLoggerChain::Ref loggerChain(deLoggerChain::Ref::New());
	
	loggerChain->AddLogger(pLoggerHistory);
	
	//no console logging to support console use in scripts
// 	loggerChain->AddLogger( deLoggerConsoleColor::Ref::New() );
	
	loggerChain->AddLogger(deLoggerFile::Ref::New(
		pVFS->OpenFileForWriting(decPath::CreatePathUnix("/logs/deigde.log"))));
	
	pEnvironmentIGDE.SetLogger(loggerChain);
}

void igdeWindowMain::pLoadStockIcons(){
	static const struct {
		igdeEnvironment::eStockIcons id;
		const char *path;
	} icons[] = {
		{igdeEnvironment::esiNew, "data/icons/stock_new.png"},
		{igdeEnvironment::esiOpen, "data/icons/stock_open.png"},
		{igdeEnvironment::esiSave, "data/icons/stock_save.png"},
		{igdeEnvironment::esiSaveAs, "data/icons/stock_save_as.png"},
		{igdeEnvironment::esiDelete, "data/icons/stock_delete.png"},
		{igdeEnvironment::esiCopy, "data/icons/stock_copy.png"},
		{igdeEnvironment::esiCut, "data/icons/stock_cut.png"},
		{igdeEnvironment::esiUndo, "data/icons/stock_undo.png"},
		{igdeEnvironment::esiRedo, "data/icons/stock_redo.png"},
		{igdeEnvironment::esiQuit, "data/icons/stock_quit.png"},
		{igdeEnvironment::esiPaste, "data/icons/stock_paste.png"},
		{igdeEnvironment::esiPlus, "data/icons/stock_plus.png"},
		{igdeEnvironment::esiMinus, "data/icons/stock_minus.png"},
		{igdeEnvironment::esiUp, "data/icons/stock_up.png"},
		{igdeEnvironment::esiDown, "data/icons/stock_down.png"},
		{igdeEnvironment::esiLeft, "data/icons/stock_left.png"},
		{igdeEnvironment::esiRight, "data/icons/stock_right.png"},
		{igdeEnvironment::esiStrongUp, "data/icons/stock_strong_up.png"},
		{igdeEnvironment::esiStrongDown, "data/icons/stock_strong_down.png"},
		{igdeEnvironment::esiStrongLeft, "data/icons/stock_strong_left.png"},
		{igdeEnvironment::esiStrongRight, "data/icons/stock_strong_right.png"},
		{igdeEnvironment::esiDuplicate, "data/icons/stock_duplicate.png"},
		{igdeEnvironment::esiSearch, "data/icons/stock_search.png"},
		{igdeEnvironment::esiWarning, "data/icons/stock_warning.png"},
		{igdeEnvironment::esiSmallPlus, "data/icons/stock_small_plus.png"},
		{igdeEnvironment::esiSmallMinus, "data/icons/stock_small_minus.png"},
		{igdeEnvironment::esiSmallUp, "data/icons/stock_small_up.png"},
		{igdeEnvironment::esiSmallDown, "data/icons/stock_small_down.png"},
		{igdeEnvironment::esiSmallLeft, "data/icons/stock_small_left.png"},
		{igdeEnvironment::esiSmallRight, "data/icons/stock_small_right.png"},
		{igdeEnvironment::esiSmallStrongUp, "data/icons/stock_small_strong_up.png"},
		{igdeEnvironment::esiSmallStrongDown, "data/icons/stock_small_strong_down.png"},
		{igdeEnvironment::esiSmallStrongLeft, "data/icons/stock_small_strong_left.png"},
		{igdeEnvironment::esiSmallStrongRight, "data/icons/stock_small_strong_right.png"},
		{igdeEnvironment::esiSmallWarning, "data/icons/stock_small_warning.png"},
		{igdeEnvironment::esiEdit, "data/icons/stock_edit.png"},
		{igdeEnvironment::esiConfig, "data/icons/stock_config.png"}
	};
	
	const int stockCount = sizeof(icons) / sizeof(icons[0]);
	int i;
	for(i=0; i<stockCount; i++){
		pStockIcons[icons[i].id] = igdeIcon::LoadPNG(pEnvironmentIGDE, icons[i].path);
	}
}

void igdeWindowMain::pLoadStockSkins(){
	deSkinManager &manager = *GetEngine()->GetSkinManager();
	
	static const struct {
		igdeEnvironment::eStockSkins id;
		const char *path;
	} skins[] = {
		{igdeEnvironment::essMissing, "/igde/materials/missing/material.deskin"},
		{igdeEnvironment::essError, "/igde/materials/error/material.deskin"},
		{igdeEnvironment::essTestMap, "/igde/materials/testmap/material.deskin"},
		{igdeEnvironment::essEditOutline, "/igde/materials/editing/outlined.deskin"},
		{igdeEnvironment::essEditRim, "/igde/materials/editing/rim.deskin"},
		{igdeEnvironment::essEditRimOutline, "/igde/materials/editing/rimOutlined.deskin"}
	};

	const int skinCount = sizeof(skins) / sizeof(skins[0]);
	int i;
	for(i=0; i<skinCount; i++){
		pStockSkins[skins[i].id] = manager.LoadSkin(skins[i].path, "/");
	}
}

void igdeWindowMain::pLoadStockRigs(){
	deRigManager &manager = *GetEngine()->GetRigManager();
	
	static const struct {
		igdeEnvironment::eStockRigs id;
		const char *path;
	} rigs[] = {
		{igdeEnvironment::esrModelCollision, "/igde/models/modelCollision.derig"},
		{igdeEnvironment::esrGhostCollision, "/igde/models/ghostCollision.derig"},
		{igdeEnvironment::esrGizmoMove, "/igde/models/gizmo/move.derig"}
	};
	const int rigCount = sizeof(rigs) / sizeof(rigs[0]);
	int i;
	for(i=0; i<rigCount; i++){
		pStockRigs[rigs[i].id] = manager.LoadRig(rigs[i].path, "/");
	}
}

void igdeWindowMain::pLoadStockModels(){
	deModelManager &manager = *GetEngine()->GetModelManager();
	
	static const struct {
		igdeEnvironment::eStockModels id;
		const char *path;
	} models[] = {
		{igdeEnvironment::esmGizmoMove, "/igde/models/gizmo/move.demodel"}
	};
	
	const int modelCount = sizeof(models) / sizeof(models[0]);
	int i;
	for(i=0; i<modelCount; i++){
		pStockModels[models[i].id] = manager.LoadModel(models[i].path, "/");
	}
}

void igdeWindowMain::pCreateGuiThemes(){
	// default theme
	pDefaultGuiTheme = igdeGuiTheme::Ref::New(igdeGuiThemeNames::defaultTheme);
	
	pDefaultGuiTheme->SetFloatProperty(igdeGuiThemePropertyNames::fontSize, 1.0f);
	
	pDefaultGuiTheme->SetIntProperty(igdeGuiThemePropertyNames::dialogPaddingLeft, 10);
	pDefaultGuiTheme->SetIntProperty(igdeGuiThemePropertyNames::dialogPaddingRight, 10);
	pDefaultGuiTheme->SetIntProperty(igdeGuiThemePropertyNames::dialogPaddingTop, 10);
	pDefaultGuiTheme->SetIntProperty(igdeGuiThemePropertyNames::dialogPaddingBottom, 10);
	pDefaultGuiTheme->SetIntProperty(igdeGuiThemePropertyNames::dialogPaddingContent, 10);
	pDefaultGuiTheme->SetIntProperty(igdeGuiThemePropertyNames::dialogPaddingButtons, 5);
	
	pGuiThemes.SetAt(pDefaultGuiTheme->GetName(), pDefaultGuiTheme);
	
	// properties theme
	igdeGuiTheme::Ref guitheme(igdeGuiTheme::Ref::New(
		igdeGuiThemeNames::properties, pDefaultGuiTheme));
	
	// guitheme->SetFloatProperty( igdeGuiThemePropertyNames::fontSize, 0.85f );
	
	guitheme->SetIntProperty(igdeGuiThemePropertyNames::groupBoxPaddingLeft, 3);
	guitheme->SetIntProperty(igdeGuiThemePropertyNames::groupBoxPaddingRight, 3);
	guitheme->SetIntProperty(igdeGuiThemePropertyNames::groupBoxPaddingTop, 3);
	guitheme->SetIntProperty(igdeGuiThemePropertyNames::groupBoxPaddingBottom, 3);
	
	guitheme->SetIntProperty(igdeGuiThemePropertyNames::textFieldPaddingLeft, 3);
	guitheme->SetIntProperty(igdeGuiThemePropertyNames::textFieldPaddingRight, 3);
	guitheme->SetIntProperty(igdeGuiThemePropertyNames::textFieldPaddingTop, 0);
	guitheme->SetIntProperty(igdeGuiThemePropertyNames::textFieldPaddingBottom, 0);
	
	guitheme->SetIntProperty(igdeGuiThemePropertyNames::spinTextFieldPaddingLeft, 3);
	guitheme->SetIntProperty(igdeGuiThemePropertyNames::spinTextFieldPaddingRight, 3);
	guitheme->SetIntProperty(igdeGuiThemePropertyNames::spinTextFieldPaddingTop, 0);
	guitheme->SetIntProperty(igdeGuiThemePropertyNames::spinTextFieldPaddingBottom, 0);
	
	guitheme->SetIntProperty(igdeGuiThemePropertyNames::comboBoxPaddingLeft, 3);
	guitheme->SetIntProperty(igdeGuiThemePropertyNames::comboBoxPaddingRight, 3);
	guitheme->SetIntProperty(igdeGuiThemePropertyNames::comboBoxPaddingTop, 0);
	guitheme->SetIntProperty(igdeGuiThemePropertyNames::comboBoxPaddingBottom, 0);
	
	guitheme->SetIntProperty(igdeGuiThemePropertyNames::buttonPaddingLeft, 2);
	guitheme->SetIntProperty(igdeGuiThemePropertyNames::buttonPaddingRight, 2);
	guitheme->SetIntProperty(igdeGuiThemePropertyNames::buttonPaddingTop, 0);
	guitheme->SetIntProperty(igdeGuiThemePropertyNames::buttonPaddingBottom, 0);
	
	guitheme->SetIntProperty(igdeGuiThemePropertyNames::checkBoxPaddingLeft, 0);
	guitheme->SetIntProperty(igdeGuiThemePropertyNames::checkBoxPaddingRight, 0);
	guitheme->SetIntProperty(igdeGuiThemePropertyNames::checkBoxPaddingTop, 0);
	guitheme->SetIntProperty(igdeGuiThemePropertyNames::checkBoxPaddingBottom, 0);
	
	guitheme->SetIntProperty(igdeGuiThemePropertyNames::tabBookPaddingLeft, 2);
	guitheme->SetIntProperty(igdeGuiThemePropertyNames::tabBookPaddingRight, 2);
	guitheme->SetIntProperty(igdeGuiThemePropertyNames::tabBookPaddingTop, 2);
	guitheme->SetIntProperty(igdeGuiThemePropertyNames::tabBookPaddingBottom, 2);
	
	pGuiThemes.SetAt(guitheme->GetName(), guitheme);
}

void igdeWindowMain::pLoadIGDEGameDefinition(){
	decPath path;
	path.SetFromNative(pConfiguration.GetPathShares());
	path.AddComponent("igde.degd");
	
	decDiskFileReader::Ref reader(decDiskFileReader::Ref::New(path.GetPathNative()));
	
	pIGDEGameDefinition = igdeGameDefinition::Ref::New(pEnvironmentIGDE);
	pIGDEGameDefinition->SetFilename(path.GetPathNative());
	pIGDEGameDefinition->SetBasePath(pConfiguration.GetPathShares());
	
	igdeXMLGameDefinition(pEnvironmentIGDE, GetLogger()).Load(reader, *pIGDEGameDefinition);
	
	GetLogger()->LogInfoFormat("IGDE", "IGDE Game Definition find content in %s",
		pConfiguration.GetPathIGDEData().GetString());
	
	deVirtualFileSystem::Ref vfs(deVirtualFileSystem::Ref::New());
	
	deVFSDiskDirectory::Ref diskContainer(deVFSDiskDirectory::Ref::New(
		decPath::CreatePathUnix("/igde"), decPath::CreatePathNative(pConfiguration.GetPathIGDEData())));
	vfs->AddContainer(diskContainer);
	
	igdeGDClassManager foundClasses;
	pIGDEGameDefinition->FindClasses(vfs, foundClasses);
	pIGDEGameDefinition->GetClassManager()->UpdateWithElementClasses(foundClasses);

	igdeGDSkinManager foundSkins;
	pIGDEGameDefinition->FindSkins(vfs, foundSkins);
	pIGDEGameDefinition->GetSkinManager()->UpdateWithFound(foundSkins);
	
	igdeGDSkyManager foundSkies;
	pIGDEGameDefinition->FindSkies(vfs, foundSkies);
	pIGDEGameDefinition->GetSkyManager()->UpdateWithFound(foundSkies);
}

void igdeWindowMain::pAddIGDEEngineModules(){
	igdeEngineController &engineController = GetEngineController();
	deModuleSystem *modsys = engineController.GetEngine()->GetModuleSystem();
	engineController.AddInternalModule(igdeScriptModule::cModule::Ref::New(modsys, *this));
}

void igdeWindowMain::pLoadTexturePropertyList(){
	deLogger &logger = *GetLogger();
	
	decPath pathFile;
	pathFile.SetFromUnix("/data/texturePropertyList.xml");
	
	if(!pVFS->ExistsFile(pathFile)){
		logger.LogInfo(LOGSOURCE, "Texture property list file not found, skipped");
		return;
	}
	
	igdeXMLLoadTexturePropertyList readXML(&logger);
	
	if(pVFS->GetFileType(pathFile) != deVFSContainer::eftRegularFile){
		logger.LogError(LOGSOURCE, "Texture property list file is not a regular file");
		DETHROW(deeInvalidParam);
	}
	
	logger.LogInfo(LOGSOURCE, "Reading texture property list file");
	readXML.ReadFromFile(pTexturePropertyList, pVFS->OpenFileForReading(pathFile));
}

void igdeWindowMain::pLoadTemplates(){
	deLogger &logger = *GetLogger();
	logger.LogInfo(LOGSOURCE, "Loading project templates");
	
	deVirtualFileSystem::Ref vfs(deVirtualFileSystem::Ref::New());
	
	const decPath basePath(decPath::CreatePathNative(pConfiguration.GetPathIGDETemplates()));
	deVFSDiskDirectory::Ref container(deVFSDiskDirectory::Ref::New(basePath));
	vfs->AddContainer(container);
	
	// find all templates located in top level directories inside the templates directories
	deCollectDirectorySearchVisitor collectDirectories;
	vfs->SearchFiles(decPath::CreatePathUnix("/"), collectDirectories);
	
	const decPath::List &dirList = collectDirectories.GetDirectories();
	const int dirCount = dirList.GetCount();
	decPath::List pathList;
	int i;
	
	for(i=0; i<dirCount; i++){
		decPath pathXml(dirList.GetAt(i));
		pathXml.AddComponent("template.xml");
		if(vfs->ExistsFile(pathXml)){
			pathList.Add(pathXml);
		}
	}
	
	// load found templates
	igdeLoadTemplate loadTemplate(&logger);
	const int count = pathList.GetCount();
	
	for(i=0; i<count; i++){
		decPath path(basePath);
		path.Add(pathList.GetAt(i));
		const decString pathXml(path.GetPathNative());
		
		path.RemoveLastComponent();
		const decString pathTemplate(path.GetPathNative());
		
		logger.LogInfoFormat(LOGSOURCE, "Loading project template '%s'",
			path.GetLastComponent().GetString());
		
		const igdeTemplate::Ref atemplate(igdeTemplate::Ref::New());
		try{
			atemplate->SetBasePath(pathTemplate);
			loadTemplate.Load(decDiskFileReader::Ref::New(pathXml), atemplate);
			
		}catch(const deException &e){
			logger.LogException(LOGSOURCE, e);
			continue;
		}
		
		if(atemplate->GetName().IsEmpty()){
			logger.LogWarn(LOGSOURCE, "Project template has empty name, skipped");
			continue;
		}
		
		pTemplates.Add(atemplate);
	}
}

void igdeWindowMain::pLoadSharedGameDefinitions(){
	deLogger &logger = *GetLogger();
	logger.LogInfo(LOGSOURCE, "Loading shared game definitions");
	
	const decPath gameDefPath(decPath::CreatePathNative(pConfiguration.GetPathIGDEGameDefs()));
	
	deVirtualFileSystem::Ref vfs(deVirtualFileSystem::Ref::New());
	
	deVFSDiskDirectory::Ref container(deVFSDiskDirectory::Ref::New(gameDefPath));
	vfs->AddContainer(container);
	
	deCollectFileSearchVisitor collectFiles("*.degd");
	vfs->SearchFiles(decPath::CreatePathUnix("/"), collectFiles);
	
	const decPath sharePath(decPath::CreatePathNative(GetEngine()->GetOS()->GetPathShare()));
	const deVirtualFileSystem::Ref &vfsAssetLibraries =
		GetEngine()->GetModuleSystem()->GetVFSAssetLibraries();
	
	const decPath::List &pathList = collectFiles.GetFiles();
	igdeXMLGameDefinition loadGameDef(pEnvironmentIGDE, &logger);
	const int count = pathList.GetCount();
	int i;
	
	for(i=0; i<count; i++){
		decPath path(gameDefPath);
		path.Add(pathList.GetAt(i));
		logger.LogInfoFormat(LOGSOURCE, "Loading shared game definition '%s'",
			pathList.GetAt(i).GetLastComponent().GetString());
			
		const igdeGameDefinition::Ref gameDefinition(igdeGameDefinition::Ref::New(pEnvironmentIGDE));
		try{
			gameDefinition->SetFilename(path.GetPathNative());
			loadGameDef.Load(decDiskFileReader::Ref::New(path.GetPathNative()), gameDefinition);
			
		}catch(const deException &e){
			logger.LogException(LOGSOURCE, e);
			continue;
		}
		
		if(gameDefinition->GetId().IsEmpty()){
			logger.LogWarn(LOGSOURCE, "Shared game definition has empty identifier, skipped");
			continue;
		}
		
		if(pSharedGameDefinitions.HasWithId(gameDefinition->GetId())){
			logger.LogWarn(LOGSOURCE, "Shared game definition has has duplicate identifier, skipped");
			continue;
		}
		
		logger.LogInfoFormat("IGDE", "Shared game definition find content in %s",
			gameDefinition->GetBasePath().GetString());
		
		vfs = deVirtualFileSystem::Ref::New();
		
		const decPath diskPath(decPath::CreatePathNative(gameDefinition->GetBasePath()));
		const decPath rootPath(decPath::CreatePathUnix(gameDefinition->GetVFSPath()));
		vfs->AddContainer(deVFSDiskDirectory::Ref::New(rootPath, diskPath, true));
		
		if(sharePath.IsParentOf(diskPath) && vfsAssetLibraries->GetContainers().GetCount() > 0){
			decPath relPath(diskPath.RelativePath(sharePath, true));
			relPath.SetPrefix("/");
			vfs->AddContainer(deVFSRedirect::Ref::New(rootPath, relPath, vfsAssetLibraries, true));
		}
		
		igdeGDClassManager foundClasses;
		gameDefinition->FindClasses(vfs, foundClasses);
		gameDefinition->GetClassManager()->UpdateWithElementClasses(foundClasses);
		
		igdeGDSkinManager foundSkins;
		gameDefinition->FindSkins(vfs, foundSkins);
		gameDefinition->GetSkinManager()->UpdateWithFound(foundSkins);
		
		igdeGDSkyManager foundSkies;
		gameDefinition->FindSkies(vfs, foundSkies);
		gameDefinition->GetSkyManager()->UpdateWith(foundSkies);
		
		pSharedGameDefinitions.Add(gameDefinition);
	}
}

void igdeWindowMain::pCreateActions(){
	pActionGameNew = cActionGameNew::Ref::New(*this);
	pActionGameOpen = cActionGameOpen::Ref::New(*this);
	pActionGameSave = cActionGameSave::Ref::New(*this);
	pActionGameSaveAs = cActionGameSaveAs::Ref::New(*this);
	pActionGameSettings = cActionGameSettings::Ref::New(*this);
	pActionGameQuit = cActionGameQuit::Ref::New(*this);
	pActionGameReloadXMLElementClasses = cActionGameReloadXMLElementClasses::Ref::New(*this);
	
	pActionSettingsEngine = cActionSettingsEngine::Ref::New(*this);
	pActionSettingsIgde = cActionSettingsIgde::Ref::New(*this);
	pActionSettingsTexPropList = cActionSettingsTexPropList::Ref::New(*this);
	pActionSettingsLogging = cActionSettingsLogging::Ref::New(*this);
}

void igdeWindowMain::pCreateSharedModelCollisionRig(){
	class igdeWindowMain_SharedModelCollisionRigBuilder : public deRigBuilder{
	public:
		void BuildRig(deRig *rig) override{
			rig->SetModelCollision(true);
		}
	} builder;
	pSharedModelCollisionRig = GetEngineController().GetEngine()->GetRigManager()->
		CreateRig("_#IGDE_SharedModelCollisionRig", builder);
}



void igdeWindowMain::pCreateToolBarGame(){
	pTBGame = igdeToolBar::Ref::New(pEnvironmentIGDE);
	pUIHelper->ToolBarButton(pTBGame, pActionGameNew);
	pUIHelper->ToolBarButton(pTBGame, pActionGameOpen);
	pUIHelper->ToolBarButton(pTBGame, pActionGameSave);
	pUIHelper->ToolBarButton(pTBGame, pActionGameReloadXMLElementClasses);
}

void igdeWindowMain::pRebuildToolBarEditors(){
	pFraEditors->RemoveAllChildren();
	
	decStringList moduleIDs;
	pModuleManager->GetModules().Visit([&](const igdeEditorModuleDefinition &md){
		if(md.IsModuleRunning()){
			moduleIDs.Add(md.GetID());
		}
	});
	moduleIDs.SortAscending();
	
	igdeToggleButton::Ref button;
	igdeAction::Ref action;
	
	moduleIDs.Visit([&](const decString &name){
		igdeEditorModuleDefinition &moduleDef = *pModuleManager->GetModuleWithID(name);
		if(!moduleDef.IsModuleRunning() || !moduleDef.GetModule()){
			return;
		}
		
		igdeIcon::Ref icon;
		if(!moduleDef.GetIconSmall().IsEmpty()){
			try{
				icon = igdeIcon::LoadPNG(*moduleDef.GetModule(), moduleDef.GetIconSmall());
				
			}catch(const deException &e){
				GetLogger()->LogException(LOGSOURCE, e);
			}
		}
		
		if(!icon){
			icon = pStockIcons[igdeEnvironment::esiWarning];
		}
		
		//pUIHelper->ToolBarToggleButton( pTBEditors, new cActionWindowEditor( *this, moduleDef, true/*false*/ ), true );
		
		action = cActionWindowEditor::Ref::New(*this, moduleDef, true/*false*/);
		action->SetText("");
		
		pUIHelper->ToggleButton(button, action);
		button->SetStyle(igdeButton::ebsToolBar);
		pFraEditors->AddChild(button);
	});
}



void igdeWindowMain::pCreateMenu(){
	pMenuGame = igdeMenuCascade::Ref::New(pEnvironmentIGDE, "@Igde.MainWindow.Menu.Game", deInputEvent::ekcG);
	pCreateMenuGame(pMenuGame);
	
	pMenuSettings = igdeMenuCascade::Ref::New(pEnvironmentIGDE, "@Igde.MainWindow.Menu.Settings", deInputEvent::ekcS);
	pCreateMenuSettings(pMenuSettings);
	
	pMenuWindow = igdeMenuCascade::Ref::New(pEnvironmentIGDE, "@Igde.MainWindow.Menu.Window", deInputEvent::ekcW);
}

void igdeWindowMain::pCreateMenuGame(igdeMenuCascade &menu){
	menu.AddChild(igdeMenuCommand::Ref::New(pEnvironmentIGDE, pActionGameNew));
	menu.AddChild(igdeMenuCommand::Ref::New(pEnvironmentIGDE, pActionGameOpen));
	pMenuRecentProjects = igdeMenuCascade::Ref::New(pEnvironmentIGDE,
		"@Igde.MainWindow.Menu.RecentProjects", pIconGameOpen);
	menu.AddChild(pMenuRecentProjects);
	menu.AddChild(igdeMenuCommand::Ref::New(pEnvironmentIGDE, pActionGameSave));
	menu.AddChild(igdeMenuCommand::Ref::New(pEnvironmentIGDE, pActionGameSaveAs));
	
	menu.AddChild(igdeMenuSeparator::Ref::New(pEnvironmentIGDE));
	menu.AddChild(igdeMenuCommand::Ref::New(pEnvironmentIGDE, pActionGameSettings));
	
	menu.AddChild(igdeMenuSeparator::Ref::New(pEnvironmentIGDE));
	menu.AddChild(igdeMenuCommand::Ref::New(pEnvironmentIGDE, pActionGameReloadXMLElementClasses));
	
	menu.AddChild(igdeMenuSeparator::Ref::New(pEnvironmentIGDE));
	menu.AddChild(igdeMenuCommand::Ref::New(pEnvironmentIGDE, pActionGameQuit));
}

void igdeWindowMain::pCreateMenuSettings(igdeMenuCascade &menu){
	menu.AddChild(igdeMenuCommand::Ref::New(pEnvironmentIGDE, pActionSettingsEngine));
	menu.AddChild(igdeMenuCommand::Ref::New(pEnvironmentIGDE, pActionSettingsIgde));
	menu.AddChild(igdeMenuCommand::Ref::New(pEnvironmentIGDE, pActionSettingsTexPropList));
	menu.AddChild(igdeMenuCommand::Ref::New(pEnvironmentIGDE, pActionSettingsLogging));
}

void igdeWindowMain::pUpdateMenuRecentProjects(igdeMenuCascade &menu){
	const decStringList &list = pConfiguration.GetRecentProjectList();
	const int count = list.GetCount();
	igdeAction::Ref action;
	igdeWidget::Ref entry;
	int i;
	
	menu.RemoveAllChildren();
	
	for(i=0; i<count; i++){
		action = cActionGameOpenRecent::Ref::New(*this, list.GetAt(i));
		entry = igdeMenuCommand::Ref::New(pEnvironmentIGDE, action);
		menu.AddChild(entry);
	}
}

void igdeWindowMain::pUpdateMenuWindow(igdeMenuCascade &menu){
	// remove all windows from menu
	menu.RemoveAllChildren();
	
	// find all running modules and sort them by name
	decStringList addModules;
	
	pModuleManager->GetModules().Visit([&](const igdeEditorModuleDefinition &md){
		if(md.IsModuleRunning()){
			addModules.Add(md.GetID());
		}
	});
	addModules.SortAscending();
	
	// add a menu entry for each module
	addModules.Visit([&](const decString &name){
		menu.AddChild(igdeMenuOption::Ref::New(pEnvironmentIGDE, cActionWindowEditor::Ref::New(
			*this, *pModuleManager->GetModuleWithID(name), true)));
	});
}

void igdeWindowMain::pUpdateWPContextList(){
	if(!pWPMetaContextList){
		return;
	}
	
	auto activeModule = pModuleManager->GetActiveModule();
	if(activeModule){
		auto module = activeModule->GetModule();
		if(module){
			pWPMetaContextList->SetData(module->GetEditorWindow()->GetMetaContexts());
			return;
		}
	}
	
	pWPMetaContextList->SetData({});
}



void igdeWindowMain::pUpdatePauseUpdating(){
	pPauseUpdating = GetWindowState() == ewsMinimized;
}

void igdeWindowMain::pLoadXMLElementClasses(igdeGameProject &gameProject){
	decTimer timer;
	igdeXMLElementClass loader(GetLogger());
	gameProject.GetXMLEClassGameDefinition()->GetClassManager()->RemoveAll();
	
	deVirtualFileSystem::Ref vfs(deVirtualFileSystem::Ref::New());
	
	deVFSContainer::Ref container;
	decPath pathData(decPath::CreatePathNative(gameProject.GetDirectoryPath()));
	pathData.AddUnixPath(gameProject.GetPathData());
	container = deVFSDiskDirectory::Ref::New(pathData);
	vfs->AddContainer(container);
	
	const decStringList &pathList = gameProject.GetProjectGameDefinition()->GetClassManager()->GetAutoFindPath();
	const int pathCount = pathList.GetCount();
	int i;
	for(i=0; i<pathCount; i++){
		const decString &path = pathList.GetAt(i);
		GetLogger()->LogInfoFormat(LOGSOURCE, "Load XML Element Classes: %s", path.GetString());
		loader.LoadElementClasses(*gameProject.GetXMLEClassGameDefinition()->GetClassManager(),
			vfs, decPath::CreatePathUnix(path));
	}
	GetLogger()->LogInfoFormat(LOGSOURCE, "Load XML Element Classes done: %.1fs (%d found)",
		timer.GetElapsedTime(), gameProject.GetXMLEClassGameDefinition()->GetClassManager()->GetClasses().GetCount());
	
	// DEBUG
	/*
	const igdeGDClassManager &gdClasses = *gameProject.GetXMLEClassGameDefinition()->GetClassManager();
	const int count = gdClasses.GetCount();
	int i;
	for(i=0; i<count; i++){
		const igdeGDClass &gdClass = *gdClasses.GetAt(i);
		GetLogger()->LogInfoFormat(LOGSOURCE, "XMLEClass: %s%s", gdClass.GetName().GetString(),
			projectClasses.HasNamed(gdClass.GetName()) ? "(existing in project)" : "");
	}
	*/
	// DEBUG
}

void igdeWindowMain::pFindAndAddSkins(igdeGameProject &gameProject){
	decTimer timer;
	const igdeFilePattern::List &patterns = pLoadSaveSystem->GetOpenFilePatternList(igdeLoadSaveSystem::efplSkin);
	igdeGameDefinition &gameDefinition = *gameProject.GetFoundGameDefinition();
	
	igdeGDSkinManager &gdskins = *gameDefinition.GetSkinManager();
	gdskins.RemoveAllSkins();
	
	deVirtualFileSystem::Ref vfs(deVirtualFileSystem::Ref::New());
	
	deVFSContainer::Ref container;
	decPath pathData(decPath::CreatePathNative(gameProject.GetDirectoryPath()));
	pathData.AddUnixPath(gameProject.GetPathData());
	container = deVFSDiskDirectory::Ref::New(pathData);
	vfs->AddContainer(container);
	
	gameProject.GetProjectGameDefinition()->GetSkinManager()->GetAutoFindPath().Visit([&](const decString &path){
		GetLogger()->LogInfoFormat(LOGSOURCE, "Find Skins: %s", path.GetString());
		
		const decPath searchPath(decPath::CreatePathUnix(path));
		patterns.Visit([&](const igdeFilePattern &pattern){
			gdskins.FindAndAddSkins(vfs, searchPath, pattern.GetPattern());
		});
	});
	GetLogger()->LogInfoFormat(LOGSOURCE, "Find Skins done: %.1fs (%d found)",
		timer.GetElapsedTime(), gdskins.GetSkins().GetCount());
}

void igdeWindowMain::pFindAndAddSkies(igdeGameProject &gameProject){
	decTimer timer;
	const igdeFilePattern::List &patterns = pLoadSaveSystem->GetOpenFilePatternList(igdeLoadSaveSystem::efplSky);
	igdeGameDefinition &gameDefinition = *gameProject.GetFoundGameDefinition();
	
	igdeGDSkyManager &gdskies = *gameDefinition.GetSkyManager();
	gdskies.RemoveAllSkies();
	
	deVirtualFileSystem::Ref vfs(deVirtualFileSystem::Ref::New());
	
	deVFSContainer::Ref container;
	decPath pathData(decPath::CreatePathNative(gameProject.GetDirectoryPath()));
	pathData.AddUnixPath(gameProject.GetPathData());
	container = deVFSDiskDirectory::Ref::New(pathData);
	vfs->AddContainer(container);
	
	gameProject.GetProjectGameDefinition()->GetSkyManager()->GetAutoFindPath().Visit([&](const decString &path){
		GetLogger()->LogInfoFormat(LOGSOURCE, "Find Skies: %s", path.GetString());
		
		const decPath searchPath(decPath::CreatePathUnix(path));
		patterns.Visit([&](const igdeFilePattern &pattern){
			gdskies.FindAndAddSkies(vfs, searchPath, pattern.GetPattern());
		});
	});
	GetLogger()->LogInfoFormat(LOGSOURCE, "Find Skies done: %.1fs (%d found)",
		timer.GetElapsedTime(), gdskies.GetSkies().GetCount());
}
