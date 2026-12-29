local local1 = 0
MapInfo = {}
MapInfo.Camera = {}
MapInfo.Area = {}
MapInfo.Pos = {}
MapInfo.FixNpcInfo = {}
MapInfo.PopPos = {}
MapInfo.PopEnmInfo = {}
MapInfo.PopAreaInfo = {}
MapInfo.Camera.X0 = -4.05
MapInfo.Camera.Z0 = 3.7
MapInfo.Camera.X1 = 4.15
MapInfo.Camera.Z1 = 12
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = -3.5,
  Y0 = -2.5,
  Z0 = 3.8,
  X1 = -1.5,
  Y1 = 2,
  Z1 = 3.6,
  Action = 0,
  MapType = 25,
  MapNo = 4,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = 0,
  Y0 = -2.5,
  Z0 = 3.8,
  X1 = 3,
  Y1 = 2,
  Z1 = 3.6,
  Action = 0,
  MapType = 25,
  MapNo = 4,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = -4.3,
  Y0 = -2.5,
  Z0 = 6.5,
  X1 = -4.1,
  Y1 = 2,
  Z1 = 8.5,
  Action = 0,
  MapType = 25,
  MapNo = 6,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = 4.2,
  Y0 = -2.5,
  Z0 = 4.5,
  X1 = 4.4,
  Y1 = 2,
  Z1 = 7.5,
  Action = 0,
  MapType = 25,
  MapNo = 8,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = 4.2,
  Y0 = -2.5,
  Z0 = 9.5,
  X1 = 4.4,
  Y1 = 2,
  Z1 = 11.5,
  Action = 0,
  MapType = 25,
  MapNo = 8,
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
if CheckGameFlag(125) == false then
  local1 = local1 + 1
  MapInfo.FixNpcInfo[local1] = {
    ID = 58,
    Size = 2,
    Attr = 2,
    ScriptName = "/script/event/tre2507.lbn",
    X = -3.2136,
    Y = 0.0078,
    Z = 10.1392
  }
end
MapInfo.FixNpcInfoNum = local1
local1 = 1
MapInfo.PopPos[local1] = {
  X = -2.5544,
  Y = 0.0078,
  Z = 7.3391
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = 1.5276,
  Y = 0.0078,
  Z = 5.2319
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = 2.3735,
  Y = 0.0078,
  Z = 9.3677
}
MapInfo.PopPosNum = local1
local1 = 1
MapInfo.PopEnmInfo[local1] = {ID = 9}
MapInfo.PopEnmNum = local1
MapInfo.PopNum = 2
MapInfo.PopTime = 8
SetFieldBgmNo(8)
