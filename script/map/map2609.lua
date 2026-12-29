local local1 = 0
MapInfo = {}
MapInfo.Camera = {}
MapInfo.Area = {}
MapInfo.Pos = {}
MapInfo.FixNpcInfo = {}
MapInfo.PopPos = {}
MapInfo.PopEnmInfo = {}
MapInfo.PopAreaInfo = {}
MapInfo.Camera.X0 = -6.05
MapInfo.Camera.Z0 = -0.2
MapInfo.Camera.X1 = 0.05
MapInfo.Camera.Z1 = 6
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = -6,
  Y0 = -2,
  Z0 = -0.1,
  X1 = 0,
  Y1 = 2,
  Z1 = -0.30000000000000004,
  Action = 0,
  MapType = 26,
  MapNo = 5,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = -6.1,
  Y0 = -2,
  Z0 = -0.5,
  X1 = -6.3,
  Y1 = 2,
  Z1 = 5.5,
  Action = 0,
  MapType = 26,
  MapNo = 8,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = 0.1,
  Y0 = -2,
  Z0 = -0.5,
  X1 = 0.30000000000000004,
  Y1 = 2,
  Z1 = 5.5,
  Action = 0,
  MapType = 26,
  MapNo = 10,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = -6,
  Y0 = -2,
  Z0 = 6.1,
  X1 = 0,
  Y1 = 2,
  Z1 = 6.3,
  Action = 0,
  MapType = 26,
  MapNo = 13,
  PosNo = -1
}
MapInfo.AreaNum = local1
local1 = 1
MapInfo.Pos[local1] = {
  X = 0,
  Y = 1,
  Z = 0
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
  X = -9.7918,
  Y = 0.0078,
  Z = 0
}
MapInfo.PosNum = local1
local1 = 0
if CheckGameFlag(127) == false then
  local1 = local1 + 1
  MapInfo.FixNpcInfo[local1] = {
    ID = 58,
    Size = 2,
    Attr = 2,
    ScriptName = "/script/event/tre2609.lbn",
    X = -4.9782,
    Y = 0.0078,
    Z = 1.43164
  }
end
MapInfo.FixNpcInfoNum = local1
local1 = 1
MapInfo.PopPos[local1] = {
  X = -4.145,
  Y = 0.0078,
  Z = 0.7935
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = -1.7952,
  Y = 0.0078,
  Z = 0.7935
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = -4.1367,
  Y = 0.0078,
  Z = 4.7993
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = -1.7869,
  Y = 0.0078,
  Z = 4.7993
}
MapInfo.PopPosNum = local1
local1 = 1
MapInfo.PopEnmInfo[local1] = {ID = 8}
local1 = local1 + 1
MapInfo.PopEnmInfo[local1] = {ID = 18}
local1 = local1 + 1
MapInfo.PopEnmInfo[local1] = {ID = 31}
local1 = local1 + 1
MapInfo.PopEnmInfo[local1] = {ID = 9}
MapInfo.PopEnmNum = local1
MapInfo.PopNum = 2
MapInfo.PopTime = 10
SetFieldBgmNo(8)
