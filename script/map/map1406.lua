local local1 = 0
MapInfo = {}
MapInfo.Camera = {}
MapInfo.Area = {}
MapInfo.Pos = {}
MapInfo.FixNpcInfo = {}
MapInfo.PopPos = {}
MapInfo.PopEnmInfo = {}
MapInfo.PopAreaInfo = {}
MapInfo.Camera.X0 = -12
MapInfo.Camera.Z0 = 3.8
MapInfo.Camera.X1 = -4
MapInfo.Camera.Z1 = 12
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = -11,
  Y0 = -2,
  Z0 = 3.9,
  X1 = -8,
  Y1 = 0.3,
  Z1 = 3.7,
  Action = 0,
  MapType = 14,
  MapNo = 3,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = -7,
  Y0 = 0.3,
  Z0 = 3.9,
  X1 = -5,
  Y1 = 2,
  Z1 = 3.7,
  Action = 0,
  MapType = 14,
  MapNo = 3,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = -3.7,
  Y0 = -2,
  Z0 = 10,
  X1 = -3.9,
  Y1 = 2,
  Z1 = 8,
  Action = 0,
  MapType = 14,
  MapNo = 7,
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
MapInfo.PosNum = local1
local1 = 0
if CheckGameFlag(118) == false then
  local1 = local1 + 1
  MapInfo.FixNpcInfo[local1] = {
    ID = 58,
    Size = 2,
    Attr = 2,
    ScriptName = "/script/event/tre1406.lbn",
    X = -5.6736,
    Y = 0.0078,
    Z = 9.0117
  }
end
MapInfo.FixNpcInfoNum = local1
local1 = 1
MapInfo.PopPos[local1] = {
  X = -7.5264,
  Y = 0.0078,
  Z = 6.5535
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = -5.5486,
  Y = 0.0078,
  Z = 8.5574
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = -5.8298,
  Y = 0.5078,
  Z = 5.8667
}
MapInfo.PopPosNum = local1
local1 = 1
MapInfo.PopEnmInfo[local1] = {ID = 42}
local1 = local1 + 1
MapInfo.PopEnmInfo[local1] = {ID = 23}
MapInfo.PopEnmNum = local1
MapInfo.PopNum = 2
MapInfo.PopTime = 8
SetFieldBgmNo(6)
