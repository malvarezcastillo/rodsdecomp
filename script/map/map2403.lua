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
MapInfo.Camera.Z0 = -14
MapInfo.Camera.X1 = 14
MapInfo.Camera.Z1 = -3
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = 4,
  Y0 = -2.5,
  Z0 = -2.9,
  X1 = 7,
  Y1 = 2,
  Z1 = -2.6999999999999997,
  Action = 0,
  MapType = 24,
  MapNo = 6,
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
if CheckGameFlag(173) == false then
  local1 = local1 + 1
  MapInfo.FixNpcInfo[local1] = {
    ID = 58,
    Size = 2,
    Attr = 2,
    ScriptName = "/script/event/tre2403.lbn",
    X = 6.0017,
    Y = -0.2422,
    Z = -4.5859
  }
end
MapInfo.FixNpcInfoNum = local1
local1 = 1
MapInfo.PopPos[local1] = {
  X = 5.97,
  Y = -0.2422,
  Z = -4.7231
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = 10.0554,
  Y = -0.4922,
  Z = -8.157
}
MapInfo.PopPosNum = local1
local1 = 1
MapInfo.PopEnmInfo[local1] = {ID = 35}
local1 = local1 + 1
MapInfo.PopEnmInfo[local1] = {ID = 46}
MapInfo.PopEnmNum = local1
MapInfo.PopNum = 2
MapInfo.PopTime = 10
SetFieldBgmNo(8)
