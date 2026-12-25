package core

import (
	"fmt"
	"io/ioutil"
	"logger"
	"os"
	"os/exec"
	"path"
	"regexp"
	"strconv"
	"strings"
	"syscall"
	"time"
)

func Startup(cfg StartupConfig, envCfg EnvConfig) bool {
	if !initVersionMap(cfg.RootPath, cfg.Kernel, cfg.Control, cfg.Library, cfg.Software) {
		logger.Error("init version map error")
		return false
	}
	if v, ok := versionMap[cfg.Library]; !ok {
		logger.Error("library path (%s) version not found", cfg.Library)
		return false
	} else if v.Latest == "" {
		logger.Error("latest library version not found")
		return false
	}
	if v, ok := versionMap[cfg.Software]; !ok {
		logger.Error("software path (%s) not found", cfg.Software)
		return false
	} else if v.Latest == "" {
		logger.Error("latest software version not found")
		return false
	}

	if cfg.RemoveFlag {
		removeTempFolder(cfg.RootPath)
		removeOldVersions(cfg.RootPath)
	}

	res := tryVersion(cfg, envCfg, true)
	if res {
		logger.Info("run latest verion success")
	} else {
		logger.Error("run latest version error")
		if versionMap[cfg.Software].Secondary != "" || versionMap[cfg.Library].Secondary != "" {
			logger.Info("try secondary version")
			res = tryVersion(cfg, envCfg, false)
			if res {
				logger.Info("run secondary version success")
			} else {
				logger.Error("run secondary version error")
			}
		}
	}
	return res
}

func initVersionMap(rootPath, kernel, control, library, software string) bool {
	logger.Debug("root: %s, kernel: %s, control: %s, library: %s, software: %s", rootPath, kernel, control, library, software)

	versionMap = make(map[string]VersionInfo)
	if kernel != "" && !initVersion(rootPath, kernel, PKG_KERNEL) {
		logger.Error("init kernel version info error")
		return false
	}
	if control != "" && !initVersion(rootPath, control, PKG_CONTROL) {
		logger.Error("init control version info error")
		return false
	}
	if library != "" && !initVersion(rootPath, library, PKG_LIBRARY) {
		logger.Error("init library version info error")
		return false
	}
	if software != "" && !initVersion(rootPath, software, PKG_SOFTWARE) {
		logger.Error("init software version info error")
		return false
	}
	logger.Info("version map: %s", fmt.Sprint(versionMap))
	return true
}

func initVersion(root, sub string, t int) bool {
	p := path.Join(root, sub)
	_, err := os.Stat(p)
	if err != nil {
		logger.Error("path (%s) not exist", p)
		return false
	}
	fileInfos, err := ioutil.ReadDir(p)
	if err != nil {
		logger.Error("ReadDir(%s) error, %s", p, err.Error())
		return false
	}

	reg, err := regexp.Compile(`(^[0-9]+)(\.[0-9]+)*$`)
	if err != nil {
		logger.Error("regexp compile error, %s", err.Error())
		return false
	}

	var vInfo VersionInfo
	for _, fi := range fileInfos {
		if !fi.IsDir() {
			continue
		}
		if fi.Name() == "temp" {
			vInfo.Temp = path.Join(p, fi.Name())
		} else if reg.MatchString(fi.Name()) {
			if vInfo.Latest == "" {
				vInfo.Latest = fi.Name()
			} else {
				res, err := versionCompare(fi.Name(), vInfo.Latest)
				if err != nil {
					logger.Error("versionCompare(%s, %s) error, %s", fi.Name(), vInfo.Latest)
					continue
				}
				if res > 0 {
					vInfo.Olds = append(vInfo.Olds, vInfo.Latest)
					vInfo.Latest = fi.Name()
				} else {
					vInfo.Olds = append(vInfo.Olds, fi.Name())
				}
			}
		}
	}

	var idx int
	for i, v := range vInfo.Olds {
		if vInfo.Secondary == "" {
			idx = i
			vInfo.Secondary = v
		} else {
			res, err := versionCompare(vInfo.Secondary, v)
			if err != nil && res < 0 {
				idx = i
				vInfo.Secondary = v
			}
		}
	}
	if vInfo.Secondary != "" {
		vInfo.Olds = append(vInfo.Olds[:idx], vInfo.Olds[idx+1:]...)
	}
	vInfo.Type = t
	versionMap[sub] = vInfo
	return true
}

func versionInt(ver string) (major, minor, reversion int32, err error) {
	vers := strings.Split(ver, ".")
	var vInt []int32
	for _, s := range vers {
		tmp, err := strconv.Atoi(s)
		if err != nil {
			return 0, 0, 0, err
		}
		vInt = append(vInt, int32(tmp))
	}
	if len(vInt) >= 1 {
		major = vInt[0]
	}
	if len(vInt) >= 2 {
		minor = vInt[1]
	}
	if len(vInt) >= 3 {
		reversion = vInt[2]
	}
	return major, minor, reversion, nil
}

func versionCompare(v1, v2 string) (int, error) {
	major1, minor1, rev1, err := versionInt(v1)
	if err != nil {
		return 0, err
	}
	major2, minor2, rev2, err := versionInt(v2)
	if err != nil {
		return 0, err
	}
	if major1 < major2 {
		return -1, nil
	} else if major1 > major2 {
		return 1, nil
	}
	if minor1 < minor2 {
		return -1, nil
	} else if minor1 > minor2 {
		return 1, nil
	}
	if rev1 < rev2 {
		return -1, nil
	} else if rev1 > rev2 {
		return 1, nil
	}
	return 0, nil
}

func tryVersion(cfg StartupConfig, envCfg EnvConfig, latest bool) bool {
	if !setEnvs(envCfg, latest) {
		logger.Error("set env error, latest (%t)", latest)
		return false
	}

	if len(cfg.BeforeRun) > 0 && latest &&
		versionMap[cfg.Library].Secondary == "" && versionMap[cfg.Software].Secondary == "" {
		for _, c := range cfg.BeforeRun {
			if c == "" {
				continue
			}
			if runCommand(c, nil) {
				logger.Info("exec command (%s) success", c)
			} else {
				logger.Info("exec command (%s) error", c)
			}
		}
	}

	if cfg.AppName == "" {
		return true
	}
	return runApplication(cfg.RootPath, cfg.AppName, cfg.AppArgs, cfg.Duration, latest, cfg.RemoveFlag)
}

func runCommand(name string, args []string) bool {
	name, ok := replaceVersionString(name, true)
	if !ok {
		logger.Error("replace version string (%s) error", name)
		return false
	}
	if name == "" {
		logger.Error("cmd is empty")
		return false
	}
	cmd := exec.Command(name, args...)
	fmt.Println("args: ")
	fmt.Println(args)
	logger.Info("start command (%s) ....", name)
	cmd.Stderr = os.Stderr
	cmd.Stdout = os.Stdout

	if err := cmd.Start(); err != nil {
		logger.Error("command (%s) start error, %s", name, err.Error())
		return false
	}
	logger.Info("command (%s) start success, PID (%d)", name, cmd.Process.Pid)

	if err := cmd.Wait(); err != nil {
		logger.Error("command wait error, %s", err.Error())
		if out, err := cmd.CombinedOutput(); err == nil {
			logger.Info("application (%s) end output: %s", name, out)
		} else {
			logger.Info("application (%s) combineoutput error, %s", name, err.Error())
		}
		return false
	}

	flag := cmd.ProcessState.Success()
	logger.Info("command (%s) end flag (%t)", name, flag)
	if cmd.ProcessState.String() != "" {
		logger.Info("command (%s) process state string (%s)", name, cmd.ProcessState.String())
	}
	return flag
}

func runApplication(rootPath, name string, args []string, duration int, latest, removeFlag bool) bool {
	name, ok := replaceVersionString(name, latest)
	if !ok {
		logger.Error("replace version string (%s) error", name)
		return false
	}
	fullName := path.Join(rootPath, name)
	cmd := exec.Command(fullName, args...)
	logger.Info("start application (%s) ....", fullName)
	fmt.Print("args: ")
	fmt.Println(args)
	cmd.Stdout = os.Stdout
	cmd.Stderr = os.Stderr

	if err := cmd.Start(); err != nil {
		logger.Error("application (%s) start error, %s", fullName, err.Error())
		return false
	}
	logger.Info("application (%s) start success, PID (%d)", fullName, cmd.Process.Pid)

	t := time.Now()
	go testApplication(cmd.Process.Pid, duration, rootPath, !latest, removeFlag)

	if err := cmd.Wait(); err != nil {
		logger.Error("command wait error, %s", err.Error())
		if out, err := cmd.CombinedOutput(); err == nil {
			logger.Info("application (%s) end output: %s", fullName, out)
		} else {
			logger.Info("application (%s) combineoutput error, %s", fullName, err.Error())
		}
		return false
	}

	flag := cmd.ProcessState.Success()
	logger.Info("application (%s) end flag (%t)", fullName, flag)
	if cmd.ProcessState.String() != "" {
		logger.Info("application (%s) process state string (%s)", fullName, cmd.ProcessState.String())
	}

	d := time.Now().Sub(t).Seconds()
	logger.Info("application elapse seconds (%f)", d)
	if d < float64(duration) && !flag {
		logger.Info("Process (%d) run fail", cmd.ProcessState.Pid())
		return false
	}
	return true
}

func testApplication(pid, duration int, root string, latest, removeFlag bool) {
	time.Sleep(100 * time.Millisecond)
	start := time.Now()
	for {
		if err := syscall.Kill(pid, 0); err != nil {
			logger.Info("process (%d) not exist", pid)
			break
		}
		if time.Now().Sub(start).Seconds() > float64(duration) {
			logger.Info("Process (%d) run success", pid)
			if removeFlag {
				removeVersions(root, latest)
			}
			break
		}
		time.Sleep(100 * time.Millisecond)
	}
	logger.Info("testApplication thread end")
}

func removeVersions(root string, latest bool) bool {
	var res bool
	logger.Debug("version map: %s", fmt.Sprint(versionMap))
	for k, v := range versionMap {
		logger.Debug("k: %s, v: %s", k, fmt.Sprint(v))
		if v.Secondary == "" {
			continue
		}
		var tempPath, temp string
		if latest {
			tempPath = path.Join(root, k, v.Latest)
			v.Latest = ""
			temp = "latest"
		} else {
			tempPath = path.Join(root, k, v.Secondary)
			v.Secondary = ""
			temp = "secondary"
		}
		logger.Debug("tempPath: %s", tempPath)
		if tempPath != "" {
			res = removeFolder(tempPath)
			if res {
				versionMapMutex.Lock()
				versionMap[k] = v
				versionMapMutex.Unlock()
				logger.Info("remove %s folder (%s) success", temp, tempPath)
			} else {
				logger.Error("remove %s folder (%s) error", temp, tempPath)
			}
		}
	}
	return res
}

func removeTempFolder(root string) {
	for _, v := range versionMap {
		if v.Temp != "" {
			removeFolder(v.Temp)
		}
	}
}

func removeOldVersions(root string) {
	for k, v := range versionMap {
		for _, old := range v.Olds {
			if old != "" {
				removeFolder(path.Join(root, k, old))
			}
		}
	}
}

func removeFolder(p string) bool {
	if err := os.RemoveAll(p); err != nil {
		logger.Error("remove path(%s) error, %s", p, err.Error())
		return false
	}
	logger.Info("remove path(%s) success", p)
	return true
}
