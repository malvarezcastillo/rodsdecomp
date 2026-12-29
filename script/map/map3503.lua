local local1 = 0
MapInfo = {}
MapInfo.Camera = {}
MapInfo.Area = {}
MapInfo.Pos = {}
MapInfo.FixNpcInfo = {}
MapInfo.PopPos = {}
MapInfo.PopEnmInfo = {}
MapInfo.PopAreaInfo = {}
MapInfo.Camera.X0 = 2.85
MapInfo.Camera.Z0 = -7
MapInfo.Camera.X1 = 11
MapInfo.Camera.Z1 = 2.1
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = 2.6,
  Y0 = -2.5,
  Z0 = 0,
  X1 = 2.8,
  Y1 = 2,
  Z1 = -2,
  Action = 0,
  MapType = 35,
  MapNo = 2,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = 8,
  Y0 = -2.5,
  Z0 = 2.4,
  X1 = 10,
  Y1 = 2,
  Z1 = 2.2,
  Action = 0,
  MapType = 35,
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
local1 = local1 + 1
MapInfo.Pos[local1] = {
  X = 2.6,
  Y = 0.0078,
  Z = -10.5
}
MapInfo.PosNum = local1
local1 = 0
if CheckGameFlag(100) == false then
  local1 = local1 + 1
  MapInfo.FixNpcInfo[local1] = {
    ID = 58,
    Size = 2,
    Attr = 2,
    ScriptName = "/script/event/tre3503.lbn",
    X = 9.317139,
    Y = 0.0078,
    Z = -4.03637
  }
end
MapInfo.FixNpcInfoNum = local1
local1 = 1
MapInfo.PopPos[local1] = {
  X = 7.2605,
  Y = 0.0078,
  Z = -5.7524
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = 9.072,
  Y = 0.0078,
  Z = -4.0774
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = 6.4402,
  Y = 0.0078,
  Z = -3.1375
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = 8.4141,
  Y = 0.0078,
  Z = -2.7615
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = 8.6067,
  Y = 0.0078,
  Z = -0.6929
}
MapInfo.PopPosNum = local1
local1 = 1
MapInfo.PopEnmInfo[local1] = {ID = 25}
if GetGameProgress() >= 415 then
  local1 = local1 + 1
  MapInfo.PopEnmInfo[local1] = {ID = 24}
end
MapInfo.PopEnmNum = local1
MapInfo.PopNum = 3
MapInfo.PopTime = 4
SetFieldBgmNo(4)
