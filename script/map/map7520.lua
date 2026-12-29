local local1 = 0
MapInfo = {}
MapInfo.Camera = {}
MapInfo.Area = {}
MapInfo.Pos = {}
MapInfo.FixNpcInfo = {}
MapInfo.PopPos = {}
MapInfo.PopEnmInfo = {}
MapInfo.PopAreaInfo = {}
MapInfo.Camera.X0 = -3.2
MapInfo.Camera.Z0 = 8.8
MapInfo.Camera.X1 = 3.15
MapInfo.Camera.Z1 = 15.2
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = 3.2,
  Y0 = -2,
  Z0 = 9,
  X1 = 3.4,
  Y1 = 3,
  Z1 = 15,
  Action = 0,
  MapType = 75,
  MapNo = 21,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 0,
  X = 2.0623,
  Y = 0.0078,
  Z = 9.9585,
  Radius = 0.2,
  Action = 1,
  MapType = 75,
  MapNo = 5,
  PosNo = 5
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 0,
  X = -1.7505,
  Y = 0.0078,
  Z = 13.083,
  Radius = 0.2,
  Action = 1,
  MapType = 75,
  MapNo = 10,
  PosNo = 6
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
local1 = local1 + 1
MapInfo.Pos[local1] = {
  X = -7.2781,
  Y = 0.0078,
  Z = -7.8857
}
local1 = local1 + 1
MapInfo.Pos[local1] = {
  X = -5.7419,
  Y = 0.0078,
  Z = -0.1719
}
MapInfo.PosNum = local1
local1 = 0
if CheckGameFlag(179) == false then
  local1 = local1 + 1
  MapInfo.FixNpcInfo[local1] = {
    ID = 58,
    Size = 2,
    Attr = 2,
    ScriptName = "/script/event/tre7520.lbn",
    X = -2.1785,
    Y = 0.0078,
    Z = 9.9641
  }
end
MapInfo.FixNpcInfoNum = local1
local1 = 1
MapInfo.PopPos[local1] = {
  X = -0.08,
  Y = 0.0078,
  Z = 12.8
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = 1.3,
  Y = 0.0078,
  Z = 12.8
}
MapInfo.PopPosNum = local1
local1 = 1
MapInfo.PopEnmInfo[local1] = {ID = 50}
MapInfo.PopEnmNum = local1
MapInfo.PopNum = 2
MapInfo.PopTime = 8
SetFieldBgmNo(7)
