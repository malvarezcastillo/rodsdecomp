local local1 = 0
MapInfo = {}
MapInfo.Camera = {}
MapInfo.Area = {}
MapInfo.Pos = {}
MapInfo.FixNpcInfo = {}
MapInfo.PopPos = {}
MapInfo.PopEnmInfo = {}
MapInfo.PopAreaInfo = {}
MapInfo.Camera.X0 = -5
MapInfo.Camera.Z0 = -7.2
MapInfo.Camera.X1 = -1.95
MapInfo.Camera.Z1 = 7.2
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 0,
  X = -4.01,
  Y = 0,
  Z = 7.4822,
  Radius = 0.4,
  Action = 1,
  MapType = 19,
  MapNo = 0,
  PosNo = 2
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = -1.9,
  Y0 = -2,
  Z0 = -1,
  X1 = -1.7,
  Y1 = 2,
  Z1 = 2,
  Action = 0,
  MapType = 19,
  MapNo = 2,
  PosNo = -1
}
MapInfo.AreaNum = local1
local1 = 1
MapInfo.Pos[local1] = {
  X = -8.05,
  Y = 0,
  Z = -6.645
}
local1 = local1 + 1
MapInfo.Pos[local1] = {
  X = 4.03,
  Y = 0,
  Z = 6.94
}
local1 = local1 + 1
MapInfo.Pos[local1] = {
  X = -8.05,
  Y = 0,
  Z = -6.645
}
local1 = local1 + 1
MapInfo.Pos[local1] = {
  X = -3.8000000000000003,
  Y = 0.0078,
  Z = 10.4
}
MapInfo.PosNum = local1
local1 = 0
if CheckGameFlag(134) == false then
  local1 = local1 + 1
  MapInfo.FixNpcInfo[local1] = {
    ID = 58,
    Size = 2,
    Attr = 2,
    ScriptName = "/script/event/tre1901.lbn",
    X = -4.01196,
    Y = 0.0286,
    Z = 0.0371
  }
end
MapInfo.FixNpcInfoNum = local1
local1 = 1
MapInfo.PopPos[local1] = {
  X = -4.0308,
  Y = 0.0286,
  Z = 1
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = -4.0308,
  Y = 0.0286,
  Z = 3
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = -4.0308,
  Y = 0.0286,
  Z = 5
}
MapInfo.PopPosNum = local1
local1 = 1
MapInfo.PopEnmInfo[local1] = {ID = 21}
MapInfo.PopEnmNum = local1
MapInfo.PopNum = 3
MapInfo.PopTime = 12
SetFieldBgmNo(4)
