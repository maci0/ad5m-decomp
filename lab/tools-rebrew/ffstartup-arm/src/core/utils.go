package core

import (
	"logger"
	"path"
	"path/filepath"
	"strings"
)

const (
	VersionString = "%VERSION%"
)

func FullDir(str string) string {
	dir := filepath.Dir(str)
	abs, err := filepath.Abs(dir)
	if err != nil {
		return dir
	}
	return abs
}

func MakeFullPath(str, root string) string {
	if str == "." || (len(str) >= 2 && str[:2] == "./") || (len(str) >= 3 && str[:3] == "../") {
		str = path.Join(root, str)
	}
	return str
}

func MakeFullPaths(str, root, sep string) string {
	vals := strings.Split(str, sep)
	for i, v := range vals {
		vals[i] = MakeFullPath(v, root)
	}
	return strings.Join(vals, sep)
}

func SplitAndMakeFullPath(str, root, sep string) []string {
	if str == "" {
		return nil
	}
	vals := strings.Split(str, sep)
	for i, v := range vals {
		vals[i] = MakeFullPath(v, root)
	}
	return vals
}

func replaceVersionString(str string, latest bool) (string, bool) {
	if !strings.Contains(str, VersionString) {
		return str, true
	}

	tstr, ok := findPkgType(str)
	if !ok {
		logger.Error("path (%s) is invalid", tstr)
		return str, false
	}

	v, ok := versionMap[tstr]
	if !ok {
		logger.Error("path (%s) package type (%s) not valid", str, tstr)
		return str, false
	}

	var ver string
	if latest || v.Secondary == "" {
		ver = v.Latest
	} else {
		ver = v.Secondary
	}
	str = strings.Replace(str, VersionString, ver, -1)
	return str, true
}

func findPkgType(str string) (string, bool) {
	sstr := strings.Split(str, "/")
	if len(sstr) == 0 {
		logger.Error("path (%s) is invalid", str)
		return "", false
	}

	var tstr string
	for _, v := range sstr {
		if VersionString == v {
			break
		}
		tstr = v
	}

	if tstr == "" {
		return "", false
	}
	return tstr, true
}
