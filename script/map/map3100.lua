local local1 = 0
MapInfo = {}
MapInfo.Camera = {}
MapInfo.Area = {}
MapInfo.Pos = {}
MapInfo.FixNpcInfo = {}
MapInfo.Camera.X0 = -10
MapInfo.Camera.Z0 = -10
MapInfo.Camera.X1 = -4
MapInfo.Camera.Z1 = -1.7000000000000002
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = -9,
  Y0 = -2,
  Z0 = -1.6,
  X1 = -6,
  Y1 = 4,
  Z1 = -1.4000000000000001,
  Action = 0,
  MapType = 31,
  MapNo = 3,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = -5.5,
  Y0 = -2,
  Z0 = -4.8,
  X1 = -4,
  Y1 = 4,
  Z1 = -4.3999999999999995,
  Action = 2,
  Script = "/script/event/evt_0911.lbn",
  GameProgL = -1,
  GameProgH = 1000,
  EnableFlag = 319,
  DisableFlag = 324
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
  X = -13.091099999999999,
  Y = 0.0078,
  Z = 15.3026
}
MapInfo.PosNum = local1
local1 = 0
if CheckGameFlag(183) == false then
  local1 = local1 + 1
  MapInfo.FixNpcInfo[local1] = {
    ID = 58,
    Size = 2,
    Attr = 2,
    ScriptName = "/script/event/tre3100.lbn",
    X = -4.6284,
    Y = 0.0078,
    Z = -9.186
  }
end
MapInfo.FixNpcInfoNum = local1
SetFieldBgmNo(7)
