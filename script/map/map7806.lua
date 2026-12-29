local local1 = 0
MapInfo = {}
MapInfo.Camera = {}
MapInfo.Area = {}
MapInfo.Pos = {}
MapInfo.FixNpcInfo = {}
MapInfo.PopPos = {}
MapInfo.PopEnmInfo = {}
MapInfo.PopAreaInfo = {}
MapInfo.Camera.X0 = 4.8
MapInfo.Camera.Z0 = -6.3
MapInfo.Camera.X1 = 15.2
MapInfo.Camera.Z1 = 4.2
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = 5,
  Y0 = 0,
  Z0 = -6.2,
  X1 = 15,
  Y1 = 2,
  Z1 = -6.4,
  Action = 0,
  MapType = 78,
  MapNo = 3,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = 4.8,
  Y0 = 0,
  Z0 = -6,
  X1 = 4.6,
  Y1 = 2,
  Z1 = 4,
  Action = 0,
  MapType = 78,
  MapNo = 5,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = 5,
  Y0 = 0,
  Z0 = 4.2,
  X1 = 15,
  Y1 = 2,
  Z1 = 4.4,
  Action = 0,
  MapType = 78,
  MapNo = 9,
  PosNo = -1
}
MapInfo.AreaNum = local1
local1 = 1
MapInfo.Pos[local1] = {
  X = 10,
  Y = 0.5,
  Z = 9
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
if CheckGameFlag(149) == false then
  local1 = local1 + 1
  MapInfo.FixNpcInfo[local1] = {
    ID = 58,
    Size = 2,
    Attr = 2,
    ScriptName = "/script/event/tre7806.lbn",
    X = 5.7039,
    Y = 0.0078,
    Z = 2.9807
  }
end
MapInfo.FixNpcInfoNum = local1
local1 = 1
MapInfo.PopPos[local1] = {
  X = 8,
  Y = 0.0078,
  Z = -2
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = 10,
  Y = 0.0078,
  Z = -2
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = 8,
  Y = 0.0078,
  Z = 0
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = 10,
  Y = 0.0078,
  Z = 0
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = 8,
  Y = 0.0078,
  Z = 2
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = 10,
  Y = 0.0078,
  Z = 2
}
MapInfo.PopPosNum = local1
local1 = 1
MapInfo.PopEnmInfo[local1] = {ID = 11}
local1 = local1 + 1
MapInfo.PopEnmInfo[local1] = {ID = 61}
local1 = local1 + 1
MapInfo.PopEnmInfo[local1] = {ID = 38}
MapInfo.PopEnmNum = local1
MapInfo.PopNum = 6
MapInfo.PopTime = 3
SetFieldBgmNo(5)
