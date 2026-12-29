local local1 = 0
MapInfo = {}
MapInfo.Camera = {}
MapInfo.Area = {}
MapInfo.Pos = {}
MapInfo.FixNpcInfo = {}
MapInfo.PopPos = {}
MapInfo.PopEnmInfo = {}
MapInfo.PopAreaInfo = {}
MapInfo.Camera.X0 = 5.95
MapInfo.Camera.Z0 = -6.2
MapInfo.Camera.X1 = 12
MapInfo.Camera.Z1 = 0
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = 6,
  Y0 = -2,
  Z0 = -6.1,
  X1 = 12,
  Y1 = 2,
  Z1 = -6.3,
  Action = 0,
  MapType = 26,
  MapNo = 3,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = 5.9,
  Y0 = -2,
  Z0 = -6,
  X1 = 5.7,
  Y1 = 2,
  Z1 = 0,
  Action = 0,
  MapType = 26,
  MapNo = 6,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = 6,
  Y0 = -2,
  Z0 = 0.1,
  X1 = 12,
  Y1 = 2,
  Z1 = 0.30000000000000004,
  Action = 0,
  MapType = 26,
  MapNo = 11,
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
if CheckGameFlag(741) == true and CheckGameFlag(743) == false then
  local1 = local1 + 1
  MapInfo.FixNpcInfo[local1] = {
    ID = 38,
    Size = 2,
    Attr = 2,
    ScriptName = "/script/sub01/sub_0035g.lbn",
    X = 11.3908,
    Y = 0.0078,
    Z = -5.5498,
    Rot = 0
  }
end
MapInfo.FixNpcInfoNum = local1
local1 = 1
MapInfo.PopPos[local1] = {
  X = 6.98,
  Y = 0.0078,
  Z = -4.8542
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = 6.98,
  Y = 0.0078,
  Z = -1.7524
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = 8.7659,
  Y = 0.0078,
  Z = -3.1624
}
MapInfo.PopPosNum = local1
local1 = 1
MapInfo.PopEnmInfo[local1] = {ID = 31}
local1 = local1 + 1
MapInfo.PopEnmInfo[local1] = {ID = 9}
MapInfo.PopEnmNum = local1
MapInfo.PopNum = 2
MapInfo.PopTime = 8
SetFieldBgmNo(8)
