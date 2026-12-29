local local1 = 0
MapInfo = {}
MapInfo.Camera = {}
MapInfo.Area = {}
MapInfo.Pos = {}
MapInfo.FixNpcInfo = {}
MapInfo.PopPos = {}
MapInfo.PopEnmInfo = {}
MapInfo.PopAreaInfo = {}
MapInfo.Camera.X0 = -8.5
MapInfo.Camera.Z0 = -10
MapInfo.Camera.X1 = -2.5
MapInfo.Camera.Z1 = 0
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = -8.5,
  Y0 = -2,
  Z0 = 0.1,
  X1 = -2.5,
  Y1 = 2,
  Z1 = 0.30000000000000004,
  Action = 0,
  MapType = 32,
  MapNo = 1,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 0,
  X = -3.5,
  Y = 0.0078,
  Z = -8.8,
  Radius = 0.2,
  Action = 1,
  MapType = 30,
  MapNo = 0,
  PosNo = 1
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
  X = -6.8,
  Y = 0.0647,
  Z = -10
}
local1 = local1 + 1
MapInfo.Pos[local1] = {
  X = 5,
  Y = 1,
  Z = 5
}
local1 = local1 + 1
MapInfo.Pos[local1] = {
  X = -13.091099999999999,
  Y = 0.0078,
  Z = 15.3026
}
MapInfo.PosNum = local1
local1 = 0
if CheckGameFlag(187) == false then
  local1 = local1 + 1
  MapInfo.FixNpcInfo[local1] = {
    ID = 58,
    Size = 2,
    Attr = 2,
    ScriptName = "/script/event/tre3200.lbn",
    X = -7.63,
    Y = 0.0078,
    Z = -8.55
  }
end
MapInfo.FixNpcInfoNum = local1
local1 = 1
MapInfo.PopPos[local1] = {
  X = -6.4697,
  Y = 0.0078,
  Z = -8.0488
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = -7.2603,
  Y = 0.0078,
  Z = -6.7778
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = -4.6284,
  Y = 0.0078,
  Z = -6.7778
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = -5.8503,
  Y = 0.0078,
  Z = -5.4619
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = -5.4744,
  Y = 0.0078,
  Z = -3.676
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = -5.4744,
  Y = 0.0078,
  Z = -1.5142
}
MapInfo.PopPosNum = local1
local1 = 1
MapInfo.PopEnmInfo[local1] = {ID = 58}
local1 = local1 + 1
MapInfo.PopEnmInfo[local1] = {ID = 54}
MapInfo.PopEnmNum = local1
MapInfo.PopNum = 2
MapInfo.PopTime = 10
SetFieldBgmNo(7)
