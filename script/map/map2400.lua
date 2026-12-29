local local1 = 0
MapInfo = {}
MapInfo.Camera = {}
MapInfo.Area = {}
MapInfo.Pos = {}
MapInfo.FixNpcInfo = {}
MapInfo.PopPos = {}
MapInfo.PopEnmInfo = {}
MapInfo.PopAreaInfo = {}
MapInfo.Camera.X0 = -14
MapInfo.Camera.Z0 = -14
MapInfo.Camera.X1 = -4.2
MapInfo.Camera.Z1 = -2.5
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = -4.1,
  Y0 = -2.5,
  Z0 = -5,
  X1 = -3.8999999999999995,
  Y1 = 2,
  Z1 = -2.5,
  Action = 0,
  MapType = 24,
  MapNo = 2,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = -12,
  Y0 = -2.5,
  Z0 = -2.4,
  X1 = -9,
  Y1 = 2,
  Z1 = -2.1999999999999997,
  Action = 0,
  MapType = 24,
  MapNo = 4,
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
  X = -8.0115,
  Y = 0.0078,
  Z = 0.8169
}
MapInfo.PosNum = local1
local1 = 0
if CheckGameFlag(171) == false then
  local1 = local1 + 1
  MapInfo.FixNpcInfo[local1] = {
    ID = 58,
    Size = 2,
    Attr = 2,
    ScriptName = "/script/event/tre2400.lbn",
    X = -10.9932,
    Y = -0.4922,
    Z = -9.3975
  }
end
MapInfo.FixNpcInfoNum = local1
local1 = 1
MapInfo.PopPos[local1] = {
  X = -5.4172,
  Y = 0.0078,
  Z = -5.6714
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = -6.6392,
  Y = 0.0078,
  Z = -4.1675
}
MapInfo.PopPosNum = local1
local1 = 1
MapInfo.PopEnmInfo[local1] = {ID = 52}
local1 = local1 + 1
MapInfo.PopEnmInfo[local1] = {ID = 16}
MapInfo.PopEnmNum = local1
MapInfo.PopNum = 2
MapInfo.PopTime = 8
SetFieldBgmNo(8)
