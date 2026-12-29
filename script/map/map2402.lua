local local1 = 0
MapInfo = {}
MapInfo.Camera = {}
MapInfo.Area = {}
MapInfo.Pos = {}
MapInfo.FixNpcInfo = {}
MapInfo.PopPos = {}
MapInfo.PopEnmInfo = {}
MapInfo.PopAreaInfo = {}
MapInfo.Camera.X0 = -4.25
MapInfo.Camera.Z0 = -7.2
MapInfo.Camera.X1 = 4
MapInfo.Camera.Z1 = -2.5
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = -4.3,
  Y0 = -2.5,
  Z0 = -4.5,
  X1 = -4.5,
  Y1 = 2,
  Z1 = -2.5,
  Action = 0,
  MapType = 24,
  MapNo = 0,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = -4,
  Y0 = -2.5,
  Z0 = -7.1,
  X1 = 4,
  Y1 = 2,
  Z1 = -7.3,
  Action = 0,
  MapType = 24,
  MapNo = 1,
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
if CheckGameFlag(172) == false then
  local1 = local1 + 1
  MapInfo.FixNpcInfo[local1] = {
    ID = 58,
    Size = 2,
    Attr = 2,
    ScriptName = "/script/event/tre2402.lbn",
    X = 2.6885,
    Y = 0.0078,
    Z = -3.7561
  }
end
MapInfo.FixNpcInfoNum = local1
local1 = 1
MapInfo.PopPos[local1] = {
  X = -0.5295,
  Y = 0.0078,
  Z = -3.3215
}
MapInfo.PopPosNum = local1
local1 = 1
MapInfo.PopEnmInfo[local1] = {ID = 53}
MapInfo.PopEnmNum = local1
MapInfo.PopNum = 1
MapInfo.PopTime = 6
SetFieldBgmNo(8)
