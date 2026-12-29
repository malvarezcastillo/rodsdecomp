local local1 = 0
MapInfo = {}
MapInfo.Camera = {}
MapInfo.Area = {}
MapInfo.Pos = {}
MapInfo.FixNpcInfo = {}
MapInfo.Camera.X0 = 8.8
MapInfo.Camera.Z0 = -9.2
MapInfo.Camera.X1 = 15.2
MapInfo.Camera.Z1 = -2.85
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = 9,
  Y0 = -2,
  Z0 = -2.8,
  X1 = 15,
  Y1 = 2,
  Z1 = -2.6,
  Action = 0,
  MapType = 75,
  MapNo = 13,
  PosNo = -1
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
  Z = -2
}
local1 = local1 + 1
MapInfo.Pos[local1] = {
  X = 0,
  Y = 0,
  Z = 2
}
local1 = local1 + 1
MapInfo.Pos[local1] = {
  X = -13.091099999999999,
  Y = 0.0078,
  Z = 15.3026
}
local1 = local1 + 1
MapInfo.Pos[local1] = {
  X = 2,
  Y = 0,
  Z = 0
}
MapInfo.PosNum = local1
local1 = 0
if CheckGameFlag(177) == false then
  local1 = local1 + 1
  MapInfo.FixNpcInfo[local1] = {
    ID = 58,
    Size = 2,
    Attr = 2,
    ScriptName = "/script/event/tre7508.lbn",
    X = 11.8269,
    Y = 0.0078,
    Z = -8.3401
  }
end
MapInfo.FixNpcInfoNum = local1
SetFieldBgmNo(7)
