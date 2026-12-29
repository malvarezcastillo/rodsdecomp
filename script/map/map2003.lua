local local1 = 0
MapInfo = {}
MapInfo.Camera = {}
MapInfo.Area = {}
MapInfo.Pos = {}
MapInfo.FixNpcInfo = {}
MapInfo.PopPos = {}
MapInfo.PopEnmInfo = {}
MapInfo.PopAreaInfo = {}
MapInfo.Camera.X0 = -5.65
MapInfo.Camera.Z0 = -1000
MapInfo.Camera.X1 = -1.95
MapInfo.Camera.Z1 = 6.8
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = -5.7,
  Y0 = -2,
  Z0 = -2.5,
  X1 = -5.9,
  Y1 = 2,
  Z1 = 0.5,
  Action = 0,
  MapType = 20,
  MapNo = 4,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = -1.9,
  Y0 = -2,
  Z0 = -9,
  X1 = -1.7,
  Y1 = 2,
  Z1 = 9,
  Action = 0,
  MapType = 20,
  MapNo = 2,
  PosNo = -1
}
MapInfo.AreaNum = local1
local1 = 1
MapInfo.Pos[local1] = {
  X = 0.12,
  Y = 0,
  Z = 1.6157
}
local1 = local1 + 1
MapInfo.Pos[local1] = {
  X = 3,
  Y = 1,
  Z = 3
}
local1 = local1 + 1
MapInfo.Pos[local1] = {
  X = 5,
  Y = 1,
  Z = 5
}
local1 = local1 + 1
MapInfo.Pos[local1] = {
  X = -3.8000000000000003,
  Y = 0.0078,
  Z = 10.4
}
MapInfo.PosNum = local1
local1 = 0
if CheckGameFlag(138) == false then
  local1 = local1 + 1
  MapInfo.FixNpcInfo[local1] = {
    ID = 58,
    Size = 2,
    Attr = 2,
    ScriptName = "/script/event/tre2003.lbn",
    X = -3.2029,
    Y = 0.0286,
    Z = 6.075
  }
end
MapInfo.FixNpcInfoNum = local1
local1 = 1
MapInfo.PopPos[local1] = {
  X = -3.2368,
  Y = 0.0286,
  Z = -3.5
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = -3.2368,
  Y = 0.0286,
  Z = 2.5
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = -4.8647,
  Y = 0.0286,
  Z = -6
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = -4.8647,
  Y = 0.0286,
  Z = 0.5
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = -4.8647,
  Y = 0.0286,
  Z = 4
}
MapInfo.PopPosNum = local1
local1 = 1
MapInfo.PopEnmInfo[local1] = {ID = 21}
local1 = local1 + 1
MapInfo.PopEnmInfo[local1] = {ID = 31}
local1 = local1 + 1
MapInfo.PopEnmInfo[local1] = {ID = 9}
MapInfo.PopEnmNum = local1
MapInfo.PopNum = 3
MapInfo.PopTime = 8
SetFieldBgmNo(4)
