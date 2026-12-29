local local1 = 0
MapInfo = {}
MapInfo.Camera = {}
MapInfo.Area = {}
MapInfo.Pos = {}
MapInfo.FixNpcInfo = {}
MapInfo.Camera.X0 = -3
MapInfo.Camera.Z0 = -3
MapInfo.Camera.X1 = 3
MapInfo.Camera.Z1 = 3.1
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = -3,
  Y0 = -2,
  Z0 = 3.2,
  X1 = 3,
  Y1 = 2,
  Z1 = 3.4,
  Action = 0,
  MapType = 11,
  MapNo = 8,
  PosNo = 1
}
MapInfo.AreaNum = local1
local1 = 1
MapInfo.Pos[local1] = {
  X = 0,
  Y = 0,
  Z = 0
}
local1 = local1 + 1
MapInfo.Pos[local1] = {
  X = 0,
  Y = 0,
  Z = -3
}
local1 = local1 + 1
MapInfo.Pos[local1] = {
  X = 0,
  Y = 0,
  Z = 3
}
local1 = local1 + 1
MapInfo.Pos[local1] = {
  X = -3,
  Y = 0,
  Z = 0
}
local1 = local1 + 1
MapInfo.Pos[local1] = {
  X = 3,
  Y = 0,
  Z = 0
}
MapInfo.PosNum = local1
local1 = 0
if CheckGameFlag(198) == false then
  local1 = local1 + 1
  MapInfo.FixNpcInfo[local1] = {
    ID = 58,
    Size = 2,
    Attr = 2,
    ScriptName = "/script/event/tre1101.lbn",
    X = -0.0286,
    Y = 0.0078,
    Z = -1
  }
end
MapInfo.FixNpcInfoNum = local1
SetFieldBgmNo(5)
