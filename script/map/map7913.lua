local local1 = 0
MapInfo = {}
MapInfo.Camera = {}
MapInfo.Area = {}
MapInfo.Pos = {}
MapInfo.FixNpcInfo = {}
MapInfo.Camera.X0 = -3.5
MapInfo.Camera.Z0 = -3.5
MapInfo.Camera.X1 = 3.5
MapInfo.Camera.Z1 = 3.5
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = -4,
  Y0 = -2,
  Z0 = -3.2,
  X1 = 4,
  Y1 = 2,
  Z1 = -3.4,
  Action = 0,
  MapType = 79,
  MapNo = 12,
  PosNo = 3
}
MapInfo.AreaNum = local1
local1 = 1
MapInfo.Pos[local1] = {
  X = 1,
  Y = 1,
  Z = 1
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
  X = 1,
  Y = 0.0078,
  Z = 3
}
MapInfo.PosNum = local1
local1 = 0
if CheckGameFlag(197) == false then
  local1 = local1 + 1
  MapInfo.FixNpcInfo[local1] = {
    ID = 58,
    Size = 2,
    Attr = 2,
    ScriptName = "/script/event/tre7913.lbn",
    X = -0.9827,
    Y = 0.0078,
    Z = 0.1515
  }
end
MapInfo.FixNpcInfoNum = local1
SetFieldBgmNo(6)
