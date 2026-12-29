local local1 = 0
MapInfo = {}
MapInfo.Camera = {}
MapInfo.Area = {}
MapInfo.Pos = {}
MapInfo.FixNpcInfo = {}
MapInfo.PopPos = {}
MapInfo.PopEnmInfo = {}
MapInfo.PopAreaInfo = {}
MapInfo.Camera.X0 = -0.15
MapInfo.Camera.Z0 = 5.7
MapInfo.Camera.X1 = 6.15
MapInfo.Camera.Z1 = 12.2
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = 0,
  Y0 = -2,
  Z0 = 5.8,
  X1 = 6,
  Y1 = 2,
  Z1 = 5.6,
  Action = 0,
  MapType = 13,
  MapNo = 10,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = -0.2,
  Y0 = -2,
  Z0 = 6,
  X1 = -0.4,
  Y1 = 2,
  Z1 = 12,
  Action = 0,
  MapType = 13,
  MapNo = 13,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = 6.2,
  Y0 = -2,
  Z0 = 6,
  X1 = 6.4,
  Y1 = 2,
  Z1 = 12,
  Action = 0,
  MapType = 13,
  MapNo = 15,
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
if CheckGameFlag(105) == false then
  local1 = local1 + 1
  MapInfo.FixNpcInfo[local1] = {
    ID = 58,
    Size = 2,
    Attr = 2,
    ScriptName = "/script/event/tre1314.lbn",
    X = 4.537109,
    Y = 0.0078,
    Z = 7.979004
  }
end
MapInfo.FixNpcInfoNum = local1
local1 = 1
MapInfo.PopPos[local1] = {
  X = 1.344,
  Y = 0.0078,
  Z = 7.2671
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = 1.9009,
  Y = 0.0078,
  Z = 9.7405
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = 3.2222,
  Y = 0.0078,
  Z = 8.0535
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = 4.5017,
  Y = 0.0078,
  Z = 9.4458
}
MapInfo.PopPosNum = local1
local1 = 1
MapInfo.PopEnmInfo[local1] = {ID = 33}
MapInfo.PopEnmNum = local1
MapInfo.PopNum = 3
MapInfo.PopTime = 5
if CheckGameFlag(1527) == true and CheckGameFlag(1547) == true and CheckGameFlag(1551) == false then
  OffGameFlag(1547)
end
SetFieldBgmNo(5)
