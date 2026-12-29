local local1 = 0
MapInfo = {}
MapInfo.Camera = {}
MapInfo.Area = {}
MapInfo.Pos = {}
MapInfo.FixNpcInfo = {}
MapInfo.Camera.X0 = -11.2
MapInfo.Camera.Z0 = -15.2
MapInfo.Camera.X1 = -3.9
MapInfo.Camera.Z1 = -3.3
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = -3.8,
  Y0 = -2,
  Z0 = -11.5,
  X1 = -3.6,
  Y1 = 2,
  Z1 = -3.5,
  Action = 0,
  MapType = 80,
  MapNo = 1,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 0,
  X = -8,
  Y = 0.0078,
  Z = -5.3,
  Radius = 0.2,
  Action = 1,
  MapType = 35,
  MapNo = 8,
  PosNo = 4
}
MapInfo.AreaNum = local1
local1 = 1
MapInfo.Pos[local1] = {
  X = 10,
  Y = 0,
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
local1 = local1 + 1
MapInfo.Pos[local1] = {
  X = 2.6,
  Y = 0.0078,
  Z = -10.5
}
local1 = local1 + 1
MapInfo.Pos[local1] = {
  X = -0.1997,
  Y = 0.0078,
  Z = -9.5985
}
MapInfo.PosNum = local1
local1 = 0
if CheckGameFlag(157) == false then
  local1 = local1 + 1
  MapInfo.FixNpcInfo[local1] = {
    ID = 58,
    Size = 2,
    Attr = 2,
    ScriptName = "/script/event/tre8000.lbn",
    X = -8.075684,
    Y = 0.0078,
    Z = -8.207764
  }
end
MapInfo.FixNpcInfoNum = local1
SetFieldBgmNo(4)
