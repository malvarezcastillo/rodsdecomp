if CheckGameFlag(1845) == true then
  ChangeScript("/script/sub04/sub_0090b.lbn")
  return
elseif GetQuestID() ~= -1 and GetQuestID() ~= 90 then
  ChangeScript("/script/sub04/sub_0090d.lbn")
  return
elseif CheckGameFlag(1847) == true then
  ChangeScript("/script/sub04/sub_0090c.lbn")
  return
elseif CheckGameFlag(1842) == true and CheckGameFlag(1843) == true then
  ChangeScript("/script/sub04/sub_0090d.lbn")
  return
else
  ChangeScript("/script/sub04/sub_0090e.lbn")
  return
end
