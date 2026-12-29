local local1 = 0
MapInfo = {}
MapInfo.Camera = {}
MapInfo.Area = {}
MapInfo.Pos = {}
MapInfo.FixNpcInfo = {}
MapInfo.PopPos = {}
MapInfo.PopEnmInfo = {}
MapInfo.PopAreaInfo = {}
MapInfo.Camera.X0 = -3.95
MapInfo.Camera.Z0 = -12
MapInfo.Camera.X1 = 4.15
MapInfo.Camera.Z1 = -4.2
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = -4.2,
  Y0 = -2.5,
  Z0 = -7,
  X1 = -4,
  Y1 = 2,
  Z1 = -4,
  Action = 0,
  MapType = 25,
  MapNo = 0,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = 4.2,
  Y0 = -2.5,
  Z0 = -12,
  X1 = 4.4,
  Y1 = 2,
  Z1 = -10,
  Action = 0,
  MapType = 25,
  MapNo = 2,
  PosNo = -1
}
MapInfo.AreaNum = local1
local1 = 1
MapInfo.Pos[local1] = {
  X = -2.5,
  Y = 0.0078,
  Z = -5.5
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
if CheckGameFlag(123) == false then
  local1 = local1 + 1
  MapInfo.FixNpcInfo[local1] = {
    ID = 58,
    Size = 2,
    Attr = 2,
    ScriptName = "/script/event/tre2501.lbn",
    X = 3.1616,
    Y = 0.0078,
    Z = -5.498
  }
end
MapInfo.FixNpcInfoNum = local1
local1 = 1
MapInfo.PopPos[local1] = {
  X = -0.5183,
  Y = 0.0078,
  Z = -10.4478
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = -2.9961,
  Y = 0.0078,
  Z = -8.7908
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = -1.5579,
  Y = 0.0078,
  Z = -6.5
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = 1.1689,
  Y = 0.0078,
  Z = -5.7595
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = 3.1428,
  Y = 0.0078,
  Z = -6.9814
}
MapInfo.PopPosNum = local1
local1 = 1
MapInfo.PopEnmInfo[local1] = {ID = 8}
local1 = local1 + 1
MapInfo.PopEnmInfo[local1] = {ID = 51}
MapInfo.PopEnmNum = local1
MapInfo.PopNum = 2
MapInfo.PopTime = 10
SetFieldBgmNo(8)
