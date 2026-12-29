local local1 = 0
MapInfo = {}
MapInfo.Camera = {}
MapInfo.Area = {}
MapInfo.Pos = {}
MapInfo.FixNpcInfo = {}
MapInfo.PopPos = {}
MapInfo.PopEnmInfo = {}
MapInfo.PopAreaInfo = {}
MapInfo.Camera.X0 = -0.05
MapInfo.Camera.Z0 = -0.2
MapInfo.Camera.X1 = 6.05
MapInfo.Camera.Z1 = 6
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = 0,
  Y0 = -2,
  Z0 = -0.1,
  X1 = 6,
  Y1 = 2,
  Z1 = -0.30000000000000004,
  Action = 0,
  MapType = 26,
  MapNo = 6,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = -0.1,
  Y0 = -2,
  Z0 = -0.5,
  X1 = -0.30000000000000004,
  Y1 = 2,
  Z1 = 5.5,
  Action = 0,
  MapType = 26,
  MapNo = 9,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = 6.1,
  Y0 = -2,
  Z0 = -0.5,
  X1 = 6.3,
  Y1 = 2,
  Z1 = 5.5,
  Action = 0,
  MapType = 26,
  MapNo = 11,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = 0,
  Y0 = -2,
  Z0 = 6.1,
  X1 = 6,
  Y1 = 2,
  Z1 = 6.3,
  Action = 0,
  MapType = 26,
  MapNo = 14,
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
if CheckGameFlag(128) == false then
  local1 = local1 + 1
  MapInfo.FixNpcInfo[local1] = {
    ID = 58,
    Size = 2,
    Attr = 2,
    ScriptName = "/script/event/tre2610.lbn",
    X = 1.7749,
    Y = 0.0078,
    Z = 0.7763
  }
end
MapInfo.FixNpcInfoNum = local1
local1 = 1
MapInfo.PopPos[local1] = {
  X = 1.7546,
  Y = 0.0078,
  Z = 0.8206
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = 2.9785,
  Y = 0.0078,
  Z = 2.1772
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = 1.7795,
  Y = 0.0078,
  Z = 4.7659
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = 4.2234,
  Y = 0.0078,
  Z = 4.7659
}
MapInfo.PopPosNum = local1
local1 = 1
MapInfo.PopEnmInfo[local1] = {ID = 18}
local1 = local1 + 1
MapInfo.PopEnmInfo[local1] = {ID = 31}
MapInfo.PopEnmNum = local1
MapInfo.PopNum = 3
MapInfo.PopTime = 8
SetFieldBgmNo(8)
