import type { ModuleGroup } from "./contract";

/** Name parts of an Itanium symbol before its parameters: `_ZN5ffsdk8FileInfoD2Ev` gives ffsdk, FileInfo. */
export function scopeOf(symbol: string): { parts: string[]; nested: boolean } {
  let s = symbol.replace(/^_GLOBAL__sub_I_(?=_Z)/, "").replace(/^_ZT[hv][n0-9_]*_(?=[NLS0-9])/, "_Z");
  if (!s.startsWith("_Z")) return { parts: [s.replace(/\..*$/, "")], nested: false };
  s = s.slice(2).replace(/^(?:GV|Z)+/, "");
  const parts: string[] = [];
  const nested = /^N[rVK]*[RO]?/.exec(s);
  if (nested) s = s.slice(nested[0].length);
  while (s) {
    if (s.startsWith("St")) {
      parts.push("std");
      s = s.slice(2);
    } else if (/^S[sabiod]/.test(s)) {
      parts.push("std", "string");
      s = s.slice(2);
    } else if (s[0] === "L") s = s.slice(1);
    else {
      const m = /^\d+/.exec(s);
      if (!m) break;
      const end = m[0].length + Number(m[0]);
      parts.push(s.slice(m[0].length, end));
      s = s.slice(end);
      if (!nested) break;
    }
  }
  return { parts, nested: nested !== null };
}

type Module = {
  id: string;
  label: string;
  group: ModuleGroup;
  doc: string;
  /** First name part of a class or namespace, with `Ui_` removed. */
  owners?: string[];
  /** Translation units whose free functions belong here. */
  units?: string[];
  /** Free functions that neither unit nor note places. */
  symbols?: RegExp;
  /** Matches the library named in the ledger's `note`. */
  note?: RegExp;
};

// First match wins. The outermost name decides, so std::vector<Json::Value>::clear is libstdc++ code and
// Qt's QList<T> members are Qt code. Library names follow lab/firmwareexe-rebrew/DEPENDENCIES.md.
export const MODULES: Module[] = [
  { id: "app-shell", label: "Main window", group: "ui", doc: "Application start, the main window with its status bar and page stack, and the home page.", owners: ["MainWindow", "MainWindowBar", "Home", "GlobalApplication", "DrawWidget"], units: ["main.cpp", "mainWindow.cpp", "home.cpp", "GlobalApplication.cpp", "drawWidget.cpp"] },
  { id: "settings", label: "Settings pages", group: "ui", doc: "Settings, machine information, language, license, log viewer and account pages.", owners: ["Settings", "MoreInfo", "MachineInfo", "Language", "License", "FlashConfig", "ShowFirmwareLogs"], units: ["settings.cpp", "moreInfo.cpp", "machineInfo.cpp", "language.cpp", "license.cpp", "flashConfig.cpp", "showFirmwareLogs.cpp"] },
  { id: "file-browser", label: "File browser", group: "ui", doc: "Lists print files on internal storage and USB, shows thumbnails and copies files.", owners: ["ShowFileList", "ShowBigPicture"], units: ["showFileList.cpp", "showBigPicture.cpp"] },
  { id: "setup-guide", label: "Setup guide", group: "ui", doc: "The setup guide: language, network, filament, leveling and account pages.", owners: ["GuiderStart", "GuiderWifi", "GuiderQrencode", "GuiderFilament", "GuiderLevelPrint", "GuiderPrintState", "GuiderComplete"], units: ["guiderStart.cpp", "guiderWifi.cpp", "guiderQrencode.cpp", "guiderFilament.cpp", "guiderLevelPrint.cpp", "guiderPrintState.cpp", "guiderComplete.cpp"] },
  { id: "keyboard", label: "On-screen keyboard", group: "ui", doc: "The touch keyboard used for names and passwords.", owners: ["Keyboard"], units: ["keyboard.cpp"] },
  { id: "dialogs", label: "Dialogs", group: "ui", doc: "Confirmation, error, progress and wait dialogs.", owners: ["AutoCloseDialog", "CancelDialog", "CompletePrintDialog", "ConfirmDialog", "DelayDialog", "ErrorDialog", "MaintenanceDialog", "OneLableDialog", "PrintCompleteDialog", "ProgressDialog", "RecoveryProgressDialog", "ResumeDialog", "SelectDialog", "UncompressDialog", "WaitMovieBtn", "WaitMovieDialog", "message"], units: ["autoCloseDialog.cpp", "cancelDialog.cpp", "completePrintDialog.cpp", "confirmDialog.cpp", "delayDialog.cpp", "errorDialog.cpp", "maintenanceDialog.cpp", "message.cpp", "oneLableDialog.cpp", "printCompleteDialog.cpp", "progressdialog.cpp", "recoveryProgressDialog.cpp", "resumeDialog.cpp", "selectDialog.cpp", "uncompressDialog.cpp", "waitMovieBtn.cpp", "waitMovieDialog.cpp"] },
  { id: "ui-images", label: "Images and QR codes", group: "ui", doc: "Compiled-in Qt resources and translations, QR code pages and generated images.", owners: ["QrencodeApp", "TestQrencode", "MakeImg", "qCleanupResources_resource__dest_class__", "qCleanupResources_language__dest_class__"], units: ["qrencodeApp.cpp", "testQrencode.cpp", "makeImg.cpp", "qrc_resource.cpp", "qrc_language.cpp"], symbols: /^_(GLOBAL__sub_I__)?Z\d+q(Init|Cleanup)Resources_/ },

  { id: "serial-host", label: "Motion board link", group: "printer", doc: "Sends G-code and API requests to Klipper and the boards, and parses their replies.", owners: ["SerialObject", "Serial", "ClientAPI"], units: ["SerialObject.cpp", "Serial.cpp", "clientAPI.cpp"] },
  { id: "print-job", label: "Print jobs", group: "printer", doc: "Prepares, starts, pauses, resumes and finishes a print, and shows its progress.", owners: ["Print", "PrintList", "PreBuild", "UncompressPrint", "PrintSetInfo", "EXCLUDE_OBJECT", "GcodeFileInfo", "SliceInfo", "CPowerSavingModeFile"], units: ["print.cpp", "printList.cpp", "preBuild.cpp", "uncompressPrint.cpp", "powerSavingModeFile.cpp"] },
  { id: "temperature", label: "Temperature and fans", group: "printer", doc: "Target temperatures, heat-up waits and fan controls.", owners: ["CustomTemp", "SetTempDialog", "WaitTempArrive", "SetFanDialog", "SetParameter", "FanRunInfo"], units: ["customTemp.cpp", "setTempDialog.cpp", "waitTempArrive.cpp", "setFanDialog.cpp", "setParameter.cpp", "fanRunInfo.cpp"] },
  { id: "filament", label: "Filament", group: "printer", doc: "Loading, unloading, changing and clearing filament, and the extruder type.", owners: ["Filament", "LoadFilament", "UnloadFilament", "ChangeFilament", "ClearFilament", "SelectFilament", "ExtruderTypeInfo"], units: ["filament.cpp", "loadFilament.cpp", "unloadFilament.cpp", "changeFilament.cpp", "clearFilament.cpp", "selectFilament.cpp", "extruderTypeInfo.cpp"] },
  { id: "calibration", label: "Calibration", group: "printer", doc: "Factory page that moves the bed and shows the weight measured by the level probe.", owners: ["WeightAdjust"], units: ["weightAdjust.cpp"] },
  { id: "config", label: "Printer settings store", group: "printer", doc: "Reads and writes the settings file that every page and client shares.", owners: ["Config", "GetConfigFile", "platform_config", "current_version"], units: ["Config.cpp", "GetConfigFile.cpp"], symbols: /^_Z13getConfigFilev$/ },

  { id: "cloud-app", label: "FlashForge app service", group: "cloud", doc: "Registers the printer with the vendor service, posts status and handles jobs from the phone app.", owners: ["AppClient", "CloudClient", "AppNetworkManager", "HttpCmdManager", "GlobalDomainManager", "NetworkManager", "AppRegInfo", "AppPrintingInfo", "AppPostStatus", "AppDownloadInfo", "AppDelayVideoInfo", "AppLocalIDInfo", "thumbnailMgr", "StatusDetail", "StatusRsp", "StatusRspData", "PrinterStatus", "PrinterInfo", "OssUploadInfo", "UrlSaveBase64"], units: ["appClient.cpp", "CloudClient.cpp", "AppNetworkManager.cpp", "HttpCmdManager.cpp", "GlobalDomainManager.cpp", "NetworkManager.cpp", "UrlSaveBase64.cpp"] },
  { id: "cloud-flash", label: "FlashCloud client", group: "cloud", doc: "FlashCloud account, status and print job client.", owners: ["FlashClient"], units: ["FlashClient.cpp"] },
  { id: "cloud-polar", label: "Polar Cloud client", group: "cloud", doc: "Polar Cloud registration, job and status exchange over socket.io.", owners: ["PolarClient", "PolarConfig"], units: ["PolarClient.cpp", "polarConfig.cpp"] },
  { id: "cloud-messaging", label: "MQTT and chat messaging", group: "cloud", doc: "MQTT connection and the NetEase messaging client that carry remote commands.", owners: ["MqttManager", "MqttMgrRegInfo", "NimManager", "NimRegInfo"], units: ["mqttManager.cpp", "nimManager.cpp"] },
  { id: "cloud-slicing", label: "Cloud slicing dialogs", group: "cloud", doc: "Dialogs for the cloud slicing queue, progress, download and unpacking.", owners: ["CloudDecompressingDialog", "CloudDownLoadProgress", "CloudSliceProgressDialog", "CloudSliceQueueDialog", "CloudTaskLoadingDialog"], units: ["cloudDecompressingDialog.cpp", "clouddownloadProgress.cpp", "cloudSliceProgressDialog.cpp", "cloudSliceQueueDialog.cpp", "cloudTaskLoadingDialog.cpp"] },
  { id: "log-upload", label: "Log upload", group: "cloud", doc: "Uploads log archives to object storage, with request signing and encryption.", owners: ["OssLogUploader", "AesGcmUtil"], units: ["OssLogUploader.cpp", "AesGcmUtil.cpp"] },
  { id: "update", label: "Firmware update", group: "cloud", doc: "Checks for, downloads, verifies and starts firmware updates.", owners: ["UpdateManager", "UpdateMainDialog", "UpdateFirmwareDialog", "DownLoadFile", "ffupserver"], units: ["UpdateManager.cpp", "updateMainDialog.cpp", "updateFirmwareDialog.cpp", "DownLoadFile.cpp", "UpdateServer.cpp", "UpdateServerImpl.cpp"] },

  { id: "wifi", label: "Wi-Fi", group: "network", doc: "Scans, joins and monitors Wi-Fi networks, and runs the printer's own hotspot.", owners: ["WIFINAMESPACE", "NetworkWifi", "NetworkHot", "NetworkMode"], units: ["Wifi.cpp", "wifiinfo.cpp", "networkWifi.cpp", "networkHot.cpp", "networkMode.cpp"] },
  { id: "ethernet", label: "Ethernet and addresses", group: "network", doc: "Wired network page and static address settings.", owners: ["NetworkEth", "NetworkStatic"], units: ["networkEth.cpp", "networkStatic.cpp"] },
  { id: "orca-server", label: "Local HTTP server", group: "network", doc: "The LAN HTTP server and multicast service that slicers use to find the printer and send jobs.", owners: ["OrcaServer", "OrcaMulticast"], units: ["orcaServer.cpp", "orcaMulticast.cpp"] },
  { id: "tcp-server", label: "Local TCP server", group: "network", doc: "The server on the LAN control port for desktop software: commands, status and file transfer.", owners: ["ServerListener", "ffsdk"], units: ["ServerListener.cpp", "CommServer.cpp", "FileManager.cpp", "NetworkServer.cpp", "NetworkSocket.cpp"] },

  { id: "camera", label: "Camera", group: "media", doc: "Opens the camera, takes pictures and serves the video stream.", owners: ["CameraControl", "CameraFacade", "CameraRun", "InputCamera", "OutputHttp", "global_control_camera"], units: ["CameraControl.cpp", "CameraFacade.cpp", "cameraRun.cpp", "InputCamera.cpp", "OutputHttp.cpp"] },
  { id: "live-video", label: "Live video", group: "media", doc: "Publishes camera video over RTMP and builds the signed stream addresses.", owners: ["RTMPControl", "VideoNetwork", "AliLiveUrlGenerator"], units: ["RTMPControl.cpp", "videoNetwork.cpp", "AliLiveUrlGenerator.cpp"] },
  { id: "playback", label: "Pictures and time-lapse", group: "media", doc: "Pages that show, play and copy saved pictures and time-lapse videos.", owners: ["ShowCameraPicture", "PlayCameraVideo"], units: ["showCameraPicture.cpp", "playCameraVideo.cpp"] },

  { id: "system-services", label: "System services", group: "system", doc: "USB hot-plug, screen brightness and lock, serial number scanner, buzzer, crash reports, threads, logging and shared helpers.", owners: ["HotPlug", "LcdDisplay", "LcdProtect", "Scanner", "buzzerPlay", "Tool", "Utils", "QtLog"], units: ["hotPlug.cpp", "LcdDisplay.cpp", "lcdProtect.cpp", "scanner.cpp", "buzzer.cpp", "Tool.cpp", "Utils.cpp", "QtLog.cpp", "common.cpp", "CrashBacktrace.cpp", "FileHandle.cpp", "Mutex.cpp", "MutexLocker.cpp", "IOBase.cpp", "Base64.cpp", "Zip.cpp", "ZipImpl.cpp"], symbols: /(14writeCrashToFd|12crashHandler|14unwindCallback|12base64(En|De)code)|^(registerCrashHandlers|setCrashLogPath)$/ },

  { id: "lib-oss", label: "Alibaba Cloud OSS SDK", group: "library", doc: "Object storage client linked into the application, with its own copies of jsoncpp and tinyxml2.", owners: ["AlibabaCloud", "DefaultRetryStrategy", "SelectObjectStreamBuf", "tinyxml2"], note: /^(aliyun|tinyxml2|jsoncpp \((aliyun|embedded))/, symbols: /^_GLOBAL__sub_I_oss_request_init/ },
  { id: "lib-jsoncpp", label: "jsoncpp", group: "library", doc: "JSON reader and writer used by the application, version 1.9.0.", owners: ["Json"], units: ["jsoncpp.cpp", "json_reader.cpp", "json_value.cpp", "json_writer.cpp"], note: /^jsoncpp 1/ },
  { id: "lib-httplib", label: "cpp-httplib", group: "library", doc: "Header-only HTTP server and client, version 0.14.3.", owners: ["httplib"], note: /^cpp-httplib/ },
  { id: "lib-paho", label: "Eclipse Paho MQTT", group: "library", doc: "MQTT client: the C library 1.3.13 and its C++ wrapper 1.2.", owners: ["mqtt"], units: ["MQTTAsync.c", "MQTTAsyncUtils.c", "MQTTProtocolClient.c", "MQTTPersistence.c", "MQTTPacket.c", "MQTTPacketOut.c", "MQTTProtocolOut.c", "MQTTProperties.c", "MQTTPersistenceDefault.c", "MQTTReasonCodes.c", "MQTTTime.c", "WebSocket.c", "Socket.c", "SocketBuffer.c", "Tree.c", "Heap.c", "LinkedList.c", "Log.c", "Clients.c", "Messages.c", "Thread.c", "StackTrace.c", "utf-8.c", "Proxy.c", "Base64.c", "async_client.cpp", "connect_options.cpp", "create_options.cpp", "disconnect_options.cpp", "response_options.cpp", "ssl_options.cpp", "will_options.cpp", "token.cpp", "properties.cpp", "string_collection.cpp", "iclient_persistence.cpp"], note: /paho/, symbols: /^_?(MQTT|TreeRemoveKey|setRetryLoopInterval)/ },
  { id: "lib-boost", label: "Boost 1.58.0", group: "library", doc: "Regular expression, shared pointer and exception templates compiled into the application.", owners: ["boost"], units: ["instances.cpp", "regex.cpp", "cpp_regex_traits.cpp", "regex_traits_defaults.cpp", "regex_raw_buffer.cpp", "static_mutex.cpp"], note: /^boost/ },
  { id: "lib-ssio", label: "socket.io client", group: "library", doc: "Inline parts of the socket.io C++ client used by the Polar Cloud client.", owners: ["ssio", "sio"] },
  { id: "lib-zlib", label: "zlib and minizip", group: "library", doc: "Compression, version 1.2.11, with the minizip archive code.", units: ["zip.c", "unzip.c", "ioapi.c", "crc32.c", "adler32.c", "inflate.c", "inftrees.c", "inffast.c", "zutil.c"], note: /^(zlib|minizip)/ },
  { id: "lib-rtmp", label: "librtmp", group: "library", doc: "RTMP streaming protocol from RTMPDump 2.4.", units: ["rtmp.c", "amf.c", "hashswf.c", "log.c", "parseurl.c"], note: /^librtmp/ },
  { id: "lib-qrencode", label: "libqrencode", group: "library", doc: "QR code encoder, version 4.0.2.", units: ["qrencode.c", "qrinput.c", "bitstream.c", "qrspec.c", "mqrspec.c", "split.c", "mask.c", "mmask.c", "rsecc.c"], note: /^libqrencode/ },
  { id: "lib-qt", label: "Qt templates", group: "library", doc: "Qt 4.8.6 container and string code instantiated inside the application.", note: /^Qt / },
  { id: "lib-stdcxx", label: "C++ standard library", group: "library", doc: "libstdc++ containers, strings, streams and iterators instantiated inside the application (GCC 4.9.4).", owners: ["std", "__gnu_cxx", "__gthread_active_p"], note: /^libstdc/ },
  { id: "lib-crt", label: "C runtime", group: "library", doc: "Start-up and file status helpers linked from eglibc 2.19.", owners: ["_start", "__libc_csu_init", "__libc_csu_fini", "stat", "fstat", "stat64", "fstat64", "__fstat", "lstat", "atexit"], units: ["elf-init.c", "fstat.c", "stat.c", "stat64.c"] },
  { id: "other", label: "Other application code", group: "system", doc: "Application functions whose class and translation unit give no clearer home." },
];

const byOwner = new Map(MODULES.flatMap((m) => (m.owners ?? []).map((o) => [o, m.id] as const)));
const byUnit = new Map(MODULES.flatMap((m) => (m.units ?? []).map((u) => [u, m.id] as const)));

/** The first rule that names the function's owner, unit or library. */
export function moduleOf(f: { symbol: string; unit: string | null; note: string }): string {
  const owner = scopeOf(f.symbol).parts[0]?.replace(/^Ui_/, "");
  if (owner !== undefined) {
    const own = byOwner.get(owner);
    if (own) return own;
    if (/^Q[A-Z]/.test(owner)) return "lib-qt";
  }
  const unit = f.unit?.replace(/^moc_/, "");
  const named = unit === undefined ? undefined : (byUnit.get(unit) ?? (unit.endsWith(".cc") ? "lib-oss" : undefined));
  if (named) return named;
  return MODULES.find((m) => m.note?.test(f.note) || m.symbols?.test(f.symbol))?.id ?? "other";
}
