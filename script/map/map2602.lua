local local1 = 0
MapInfo = {}
MapInfo.Camera = {}
MapInfo.Area = {}
MapInfo.Pos = {}
MapInfo.FixNpcInfo = {}
MapInfo.PopPos = {}
MapInfo.PopEnmInfo = {}
MapInfo.PopAreaInfo = {}
MapInfo.Camera.X0 = -0.05
MapInfo.Camera.Z0 = -12
MapInfo.Camera.X1 = 6.05
MapInfo.Camera.Z1 = -6
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = -0.1,
  Y0 = -2,
  Z0 = -12,
  X1 = -0.30000000000000004,
  Y1 = 2,
  Z1 = -6,
  Action = 0,
  MapType = 26,
  MapNo = 1,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = 6.1,
  Y0 = -2,
  Z0 = -12,
  X1 = 6.3,
  Y1 = 2,
  Z1 = -6,
  Action = 0,
  MapType = 26,
  MapNo = 3,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = 0,
  Y0 = -2,
  Z0 = -5.9,
  X1 = 6,
  Y1 = 2,
  Z1 = -5.7,
  Action = 0,
  MapType = 26,
  MapNo = 6,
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
if CheckGameFlag(126) == false then
  local1 = local1 + 1
  MapInfo.FixNpcInfo[local1] = {
    ID = 58,
    Size = 2,
    Attr = 2,
    ScriptName = "/script/event/tre2602.lbn",
    X = 3.031,
    Y = 0.0078,
    Z = -10.596
  }
end
MapInfo.FixNpcInfoNum = local1
local1 = 1
MapInfo.PopPos[local1] = {
  X = 1.9089,
  Y = 0.0078,
  Z = -11.1548
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = 4.1648,
  Y = 0.0078,
  Z = -11.1548
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = 2.96752,
  Y = 0.0078,
  Z = -6.60742
}
MapInfo.PopPosNum = local1
local1 = 1
MapInfo.PopEnmInfo[local1] = {ID = 31}
local1 = local1 + 1
MapInfo.PopEnmInfo[local1] = {ID = 9}
MapInfo.PopEnmNum = local1
MapInfo.PopNum = 3
MapInfo.PopTime = 10
SetFieldBgmNo(8)
