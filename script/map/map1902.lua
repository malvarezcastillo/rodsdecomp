local local1 = 0
MapInfo = {}
MapInfo.Camera = {}
MapInfo.Area = {}
MapInfo.Pos = {}
MapInfo.FixNpcInfo = {}
MapInfo.PopPos = {}
MapInfo.PopEnmInfo = {}
MapInfo.PopAreaInfo = {}
MapInfo.Camera.X0 = -2.0500000000000003
MapInfo.Camera.Z0 = -7.2
MapInfo.Camera.X1 = 1
MapInfo.Camera.Z1 = 7.2
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 0,
  X = 0.0037,
  Y = 0.03,
  Z = -7.145,
  Radius = 0.4,
  Action = 1,
  MapType = 19,
  MapNo = 3,
  PosNo = 1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = -2.1,
  Y0 = -2,
  Z0 = -2,
  X1 = -2.3000000000000003,
  Y1 = 2,
  Z1 = 2,
  Action = 0,
  MapType = 19,
  MapNo = 1,
  PosNo = -1
}
MapInfo.AreaNum = local1
local1 = 1
MapInfo.Pos[local1] = {
  X = 0.0037,
  Y = 0,
  Z = -7.0027
}
local1 = local1 + 1
MapInfo.Pos[local1] = {
  X = 4.03,
  Y = 0,
  Z = 6.94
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
if CheckGameFlag(135) == false then
  local1 = local1 + 1
  MapInfo.FixNpcInfo[local1] = {
    ID = 58,
    Size = 2,
    Attr = 2,
    ScriptName = "/script/event/tre1902.lbn",
    X = 0.0115,
    Y = 0.0286,
    Z = 6.4749
  }
end
MapInfo.FixNpcInfoNum = local1
local1 = 1
MapInfo.PopPos[local1] = {
  X = 0.0037,
  Y = 0.0286,
  Z = -5
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = 0.0037,
  Y = 0.0286,
  Z = -3
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = 0.0037,
  Y = 0.0286,
  Z = -1
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = 0.0037,
  Y = 0.0286,
  Z = 1
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = 0.0037,
  Y = 0.0286,
  Z = 3
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = 0.0037,
  Y = 0.0286,
  Z = 5
}
MapInfo.PopPosNum = local1
local1 = 1
MapInfo.PopEnmInfo[local1] = {ID = 21}
local1 = local1 + 1
MapInfo.PopEnmInfo[local1] = {ID = 60}
local1 = local1 + 1
MapInfo.PopEnmInfo[local1] = {ID = 9}
MapInfo.PopEnmNum = local1
MapInfo.PopNum = 4
MapInfo.PopTime = 15
SetFieldBgmNo(4)
