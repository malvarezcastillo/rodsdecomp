local local1 = 0
MapInfo = {}
MapInfo.Camera = {}
MapInfo.Area = {}
MapInfo.Pos = {}
MapInfo.FixNpcInfo = {}
MapInfo.PopPos = {}
MapInfo.PopEnmInfo = {}
MapInfo.PopAreaInfo = {}
MapInfo.Camera.X0 = 4
MapInfo.Camera.Z0 = 3.8
MapInfo.Camera.X1 = 12
MapInfo.Camera.Z1 = 12
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = 12,
  Y0 = -2,
  Z0 = 3.9,
  X1 = 7,
  Y1 = 0.2,
  Z1 = 3.7,
  Action = 0,
  MapType = 14,
  MapNo = 5,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = 8,
  Y0 = 0.3,
  Z0 = 3.9,
  X1 = 6,
  Y1 = 2,
  Z1 = 3.7,
  Action = 0,
  MapType = 14,
  MapNo = 5,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = 3.7,
  Y0 = 0.3,
  Z0 = 7,
  X1 = 3.9,
  Y1 = 2,
  Z1 = 9,
  Action = 0,
  MapType = 14,
  MapNo = 7,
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
local1 = 1
MapInfo.Pos[local1] = {
  X = 9.5,
  Y = 0.0078,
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
  X = -14.897,
  Y = 0.5078,
  Z = -16.907999999999998
}
MapInfo.PosNum = local1
local1 = 0
if CheckGameFlag(119) == false then
  local1 = local1 + 1
  MapInfo.FixNpcInfo[local1] = {
    ID = 58,
    Size = 2,
    Attr = 2,
    ScriptName = "/script/event/tre1408.lbn",
    X = 9.1833,
    Y = 0.0078,
    Z = 8.1076
  }
end
MapInfo.FixNpcInfoNum = local1
local1 = 1
MapInfo.PopPos[local1] = {
  X = 6.9253,
  Y = 0.5078,
  Z = 5.8008
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = 9.5603,
  Y = 0.0078,
  Z = 5.356
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = 9.1797,
  Y = 0.0078,
  Z = 7.3406
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = 7.7988,
  Y = 0.0078,
  Z = 8.4438
}
MapInfo.PopPosNum = local1
local1 = 1
MapInfo.PopEnmInfo[local1] = {ID = 23}
local1 = local1 + 1
MapInfo.PopEnmInfo[local1] = {ID = 63}
MapInfo.PopEnmNum = local1
MapInfo.PopNum = 1
MapInfo.PopTime = 12
SetFieldBgmNo(6)
